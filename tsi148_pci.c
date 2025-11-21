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

/* ---------------- 1) baza rejestrów ---------------- */

volatile Tsi148_CRG_t* Tsi148_get_Base_Address(void)
{
#ifdef __QNXNTO__
//    static volatile Tsi148_CRG_t* base = 0;
    static void* dev_hdl = 0;
    static int pci_hdl = -1;
    unsigned bus_val, dev_func_val;

    unsigned* bus = &bus_val;
    unsigned* dev_func = &dev_func_val;
    //uint32_t buff_val;
    //unsigned* buff = &buff_val;
    uint32_t bar0_low, bar0_high;
    uint64_t bar0_phys;
    size_t bar0_size = 0x1000;

    if (base) return base;

    struct pci_dev_info info;
    memset(&info, 0, sizeof(info));

    info.VendorId = 0x10E3; /* TSI148_VID */
    info.DeviceId = 0x0148; /* TSI148_DID */

    /* przy³¹czamy siê do mened¿era PCI */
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
//    printf("DEBUG: CpuBaseAddress[0]=0x%08X, BaseAddressSize[0]=%u\n",
//           info.CpuBaseAddress[0], info.BaseAddressSize[0]);

    pci_find_device(info.DeviceId, info.VendorId, 0, bus, dev_func);
    printf("Found device at bus %u, dev_func %u\n", bus_val, dev_func_val);
 //   pci_read_config32(bus_val, dev_func_val, 0x10, 1, (char*)&buff_val);
 //   printf("buff_val 0x%08X\n", buff_val);

//    pci_read_config32(bus_val, dev_func_val, 0x14, 1, (char*)&buff_val);
//    printf("buff_val 0x%08X\n", buff_val);
    pci_read_config32(bus_val, dev_func_val, 0x10, 1, (char*)&bar0_low);
    pci_read_config32(bus_val, dev_func_val, 0x14, 1, (char*)&bar0_high);

    bar0_phys = ((uint64_t)bar0_high << 32) | (uint64_t)(bar0_low & ~0xFUL);
    g_bar0_phys = bar0_phys;

//    printf("BAR0 raw low = 0x%08X\n", bar0_low);
//    printf("BAR0 raw high = 0x%08X\n", bar0_high);
//    printf("BAR0 physical = 0x%016llX\n", (unsigned long long)bar0_phys);



//    if (!info.CpuBaseAddress[0] || !info.BaseAddressSize[0]) {
//        printf("TSI148: invalid BAR0 mapping information\n");
//        return 0;
//    }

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
    printf("TSI148: mapped BAR0 at virtual address %p (size: %u bytes)\n",
           v, bar0_size);
    return base;
#else
    return NULL;
#endif

//#else
//    /* tryb „domowy” – prosty bufor 4KB pozwalaj¹cy kompilowaæ i testowaæ */
//    static volatile Tsi148_CRG_t* fake = 0;
//    if (!fake) {
//        fake = (volatile Tsi148_CRG_t*)calloc(1, sizeof(Tsi148_CRG_t));
//        if (!fake) {
//            fprintf(stderr, "TSI148: calloc() failed\n");
//            return 0;
//        }
//        printf("TSI148: running in host mode (fake memory allocated)\n");
//    }
//    return fake;
//#endif
}




/* ---------------- 2) odczyt BAR0 i IRQ line ---------------- */
int TSi148_extract_INTL(uint32_t mxla_mngn_intp_intl, uint8_t* irq_line)
{
    if (irq_line)
        *irq_line = (uint8_t)(mxla_mngn_intp_intl & 0xFF); /* INTL = [7:0] */
    return 0;
}

int TSi148_extract_BAR0(uint32_t mbarl, uint32_t mbaru, uint64_t* bar0_phys)
{
    if (bar0_phys) {
        /* BAR MMIO: dolne bity [3:0] to atrybuty – maskujemy */
        *bar0_phys = ((uint64_t)mbaru << 32) | ((uint64_t)(mbarl & ~0xFUL));
    }
    return 0;
}

int TSi148_read_BaseAddr_and_Irq(uint64_t* bar0_phys, uint8_t* irq_line)
{

    volatile Tsi148_CRG_t* r = Tsi148_get_Base_Address();
    if (!r) {
        printf("TSI148: base address unavailable (mapping failed)\n");
        return -1;
    }
    /* Pola zgodnie z map¹ rejestrów (PCFS):
       - MBARL (0x10), MBARU (0x14)
       - MXLA_MNGN_INTP_INTL (0x3C) – INTL w bajcie [7:0] */
    if (bar0_phys)
        *bar0_phys = g_bar0_phys;    //policzony rejestr
    //printf("%f",bar0_phys);

    uint32_t mxla = r->pcfs.MXLA_MNGN_INTP_INTL;
    TSi148_extract_INTL(mxla, irq_line);

    return 0;
}
