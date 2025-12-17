// tsi148_pci.c
#include "tsi148_pci.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#ifdef __QNXNTO__
#include <hw/pci.h>
#include <sys/neutrino.h>
#include <sys/mman.h>
#endif

#ifdef __QNXNTO__
static uint64_t g_bar0_phys = 0;   //adres fizyczny
#endif

/* ---------------- 1) baza rejestr�w ---------------- */
/******************************************************************************/
/* volatile Tsi148_CRG_t* Tsi148_get_Base_Address(void);                      */
/* Opis: Pobiera wska�nik do zmapowanej pami�ci rejestr�w (CRG). Je�li        */
/* mapowanie jeszcze nie nast�pi�o, funkcja wyszukuje urz�dzenie na     	  */
/* magistrali PCI, odczytuje BAR0 i wykonuje mmap_device_memory.        	  */
/* Parametry wej�ciowe:                                                       */
/* - brak;                                                                    */
/* Parametry wyj�ciowe:                                                       */
/* - brak;                                                                    */
/* Warto�� zwracana:                                                          */
/* - volatile Tsi148_CRG_t* � wska�nik do struktury rejestr�w (wirtualny)     */
/* lub NULL w przypadku b��du.                     							  */
/******************************************************************************/
uint8_t IRQLine =0;
volatile Tsi148_CRG_t* Tsi148_get_Base_Address(void)
{
#ifdef __QNXNTO__
//    static volatile Tsi148_CRG_t* base = 0;
    static void* dev_hdl = 0;
    static int pci_hdl = -1;
    unsigned bus_val, dev_func_val;

    unsigned* bus = &bus_val;
    unsigned* dev_func = &dev_func_val;
    uint32_t bar0_low, bar0_high;
    uint64_t bar0_phys;
    size_t bar0_size = 0x1000;

    if (base) return base;

    struct pci_dev_info info;
    memset(&info, 0, sizeof(info));

    info.VendorId = 0x10E3; /* TSI148_VID */
    info.DeviceId = 0x0148; /* TSI148_DID */

    /* przy��czamy si� do mened�era PCI */
    pci_hdl = pci_attach(0);
    if (pci_hdl < 0) {
        printf("TSI148: pci_attach() failed\n");
        return 0;
    }

    unsigned lastbus = 0, version = 0, hardware = 0;
    if (pci_present(&lastbus, &version, &hardware) != PCI_SUCCESS) {
        printf("TSI148: pci_present() returned error\n");
        return 0;
    }

    //dev_hdl = pci_attach_device(NULL, PCI_SHARE | PCI_SEARCH_VENDEV, 0, &info);
    dev_hdl = pci_attach_device(NULL, PCI_SHARE | PCI_INIT_ALL | PCI_SEARCH_VENDEV, 0, &info);
    if (!dev_hdl) {
        printf("TSI148: pci_attach_device() failed (device not found?)\n");
        return 0;
    }

    pci_find_device(info.DeviceId, info.VendorId, 0, bus, dev_func);
  //  printf("Found device at bus %u, dev_func %u\n", bus_val, dev_func_val);

    pci_read_config32(bus_val, dev_func_val, 0x10, 1, (char*)&bar0_low);
    pci_read_config32(bus_val, dev_func_val, 0x14, 1, (char*)&bar0_high);

    bar0_phys = ((uint64_t)bar0_high << 32) | (uint64_t)(bar0_low & ~0xFUL);
    g_bar0_phys = bar0_phys;


    if (ThreadCtl(_NTO_TCTL_IO, 0) == -1) {
        printf("TSI148: ThreadCtl() failed\n");
        return 0;
    }

    void* v = mmap_device_memory(NULL,
                                 //info.BaseAddressSize[0],
    							bar0_size,
                                 PROT_READ | PROT_WRITE | PROT_NOCACHE,
                                 0,
                                 bar0_phys);

    if (v == MAP_FAILED) {
        printf("TSI148: mmap_device_memory() failed\n");
        return 0;
    }

    base = (volatile Tsi148_CRG_t*)v;
   // printf("TSI148: mapped BAR0 at virtual address %p (size: %u bytes)\n", v, bar0_size);
    return base;
#else
    return NULL;
#endif


}




/* ---------------- 2) odczyt BAR0 i IRQ line ---------------- */

/******************************************************************************/
/* int Tsi148_extract_INTL(uint32_t, uint8_t*);                               */
/* Opis: Funkcja pomocnicza wyci�gaj�ca numer linii przerwa� (INTL) z         */
/* surowej warto�ci rejestru MXLA_MNGN_INTP_INTL.                       	  */
/* Parametry wej�ciowe:                                                       */
/* - uint32_t mxla_val � warto�� odczytana z rejestru 0x3C;                   */
/* Parametry wyj�ciowe:                                                       */
/* - uint8_t* irq_line � wska�nik, pod kt�ry zostanie wpisany numer IRQ;      */
/* Warto�� zwracana:                                                          */
/* - int � 0 w przypadku sukcesu;                                             */
/******************************************************************************/

int Tsi148_extract_INTL(uint32_t mxla_mngn_intp_intl, uint8_t* irq_line)
{
    if (irq_line)
        *irq_line = (uint8_t)(mxla_mngn_intp_intl & 0xFF); /* INTL = [7:0] */
    return 0;
}



/******************************************************************************/
/* int Tsi148_read_BaseAddr_and_Irq(uint64_t*, uint8_t*);                     */
/* Opis: Odczytuje fizyczny adres bazowy (BAR0) oraz lini� przerwa� (IRQ)     */
/* korzystaj�c z wcze�niej zainicjalizowanych struktur.                 	  */
/* Parametry wej�ciowe:                                                       */
/* - brak (korzysta ze zmiennych statycznych/globalnych);                     */
/* Parametry wyj�ciowe:                                                       */
/* - uint64_t* bar0_phys � fizyczny adres mostka (BAR0);                      */
/* - uint8_t* irq_line � numer linii przerwania;                              */
/* Warto�� zwracana:                                                          */
/* - int � 0 gdy sukces, -1 gdy brak dost�pu do adresu bazowego;              */
/******************************************************************************/

int Tsi148_read_BaseAddr_and_Irq(uint64_t* bar0_phys, uint8_t* irq_line)
{

    volatile Tsi148_CRG_t* r = Tsi148_get_Base_Address();
    if (!r) {
        printf("TSI148: base address unavailable (mapping failed)\n");
        return -1;
    }
    /* Pola zgodnie z map� rejestr�w (PCFS):
       - MBARL (0x10), MBARU (0x14)
       - MXLA_MNGN_INTP_INTL (0x3C) � INTL w bajcie [7:0] */
    if (bar0_phys)
        *bar0_phys = g_bar0_phys;    //policzony rejestr
    //printf("%f",bar0_phys);

    uint32_t mxla = r->pcfs.MXLA_MNGN_INTP_INTL;
    Tsi148_extract_INTL(mxla, irq_line);

    return 0;
}

/******************************************************************************/
/* int Tsi148_Init(void);                                                     */
/* Opis: G��wna funkcja inicjalizuj�ca sterownik. Wyszukuje urz�dzenie,       */
/* mapuje pami�� i weryfikuje poprawno�� Vendor ID (0x10E3).            	  */
/* Parametry wej�ciowe:                                                       */
/* - brak;                                                                    */
/* Parametry wyj�ciowe:                                                       */
/* - brak;                                                                    */
/* Warto�� zwracana:                                                          */
/* - int � 0 w przypadku poprawnej inicjalizacji, -1 w przypadku b��du.       */
/******************************************************************************/

int Tsi148_Init(void) {
    // 1. Pr�ba pobrania adresu bazowego (to mapuje pami�� i szuka PCI)
    volatile Tsi148_CRG_t* ptr = Tsi148_get_Base_Address();

    if (ptr == NULL) {
        printf("TSI148 ERROR: Initialization failed (Device not found or mapping error).\n");
        return -1;
    }

    // 2. Opcjonalnie: sprawdzenie czy czytamy poprawne ID (szybki self-test)
    if ((ptr->pcfs.DEVI_VENI & 0xFFFF) != 0x10E3) {
         printf("TSI148 ERROR: Invalid Vendor ID read from hardware!\n");
         return -1;
    }
    Tsi148_extract_INTL(ptr->pcfs.MXLA_MNGN_INTP_INTL,&IRQLine);
    printf("TSI148 Initialized. Base: %p, VendorID: 0x%04X\n", (void*)ptr, ptr->pcfs.DEVI_VENI & 0xFFFF);
    return 0; // Sukces
}
