#include "tsi148_pci.h"
#include <stdlib.h>

#ifdef __QNXNTO__
#include <hw/pci.h>
#include <sys/neutrino.h>
#include <sys/mman.h>
#endif

/* ---------------- 1) baza rejestrów ---------------- */

volatile Tsi148_CRG_t* Tsi148_get_Base_Address(void)
{
#ifdef __QNXNTO__
    static volatile Tsi148_CRG_t* base = 0;
    static void* dev_hdl = 0;
    static int pci_hdl = -1;

    if (base) return base;

    struct pci_dev_info info = { 0 };
    info.VendorId = 0x10E3; /* TSI148_VID */
    info.DeviceId = 0x0148; /* TSI148_DID */

    pci_hdl = pci_attach(0);
    if (pci_hdl < 0 || pci_present() != 1) return 0;

    dev_hdl = pci_attach_device(NULL, PCI_SHARE | PCI_INIT_ALL, 0, &info);
    if (!dev_hdl) return 0;

    if (!info.CpuBaseAddress[0] || !info.BaseAddressSize[0]) return 0;

    if (ThreadCtl(_NTO_TCTL_IO, 0) == -1) return 0;

    void* v = mmap_device_memory(NULL,
        info.BaseAddressSize[0],
        PROT_READ | PROT_WRITE | PROT_NOCACHE,
        0,
        info.CpuBaseAddress[0]);
    if (v == MAP_FAILED) return 0;

    base = (volatile Tsi148_CRG_t*)v;
    return base;
#else
    /* tryb „domowy” – prosty bufor 4KB pozwalaj¹cy kompilowaæ i testowaæ */
    static volatile Tsi148_CRG_t* fake = 0;
    if (!fake) {
        fake = (volatile Tsi148_CRG_t*)calloc(1, sizeof(Tsi148_CRG_t));
    }
    return fake;
#endif
}

/* ---------------- 2) odczyt BAR0 i IRQ line ---------------- */

int TSi148_extract_INTL(uint32_t mxla_mngn_intp_intl, uint8_t* irq_line)
{
    if (irq_line) *irq_line = (uint8_t)(mxla_mngn_intp_intl & 0xFF); /* INTL = [7:0] */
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
    if (!r) return -1;

    /* Pola zgodnie z Twoj¹ map¹ rejestrów (PCFS):
       - MBARL (0x10), MBARU (0x14)
       - MXLA_MNGN_INTP_INTL (0x3C) – INTL w bajcie [7:0] */
    uint32_t mbarl = r->pcfs.MBARL;
    uint32_t mbaru = r->pcfs.MBARU;
    uint32_t mxla = r->pcfs.MXLA_MNGN_INTP_INTL;

    TSi148_extract_BAR0(mbarl, mbaru, bar0_phys);
    TSi148_extract_INTL(mxla, irq_line);

    return 0;
}
