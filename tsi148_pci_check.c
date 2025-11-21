// tsi148_pci_check.c
#include <stdio.h>
#include <stdint.h>
#include "tsi148_pci.h"

volatile Tsi148_CRG_t* Tsi148_PCI_Device_Test(void)
{
#ifdef __QNXNTO__
    printf("Running on QNX — using real hardware access.\n");
#else
    printf("Running in host mode (no QNX) — using fake memory.\n");
#endif
    printf("=== TSI148 PCI device test ===\n");

    uint64_t bar0_phys = 0;
    uint8_t irq_line = 0;

//    volatile Tsi148_CRG_t* base = Tsi148_get_Base_Address();
//    if (!base) {
//        printf("Error: cannot map TSI148 base address (device not found?)\n");
//        return;
//    }

    if (TSi148_read_BaseAddr_and_Irq(&bar0_phys, &irq_line) == 0) {
        printf("TSI148 found and mapped successfully!\n");
//        printf("BAR0 physical address: 0x%016llX\n",
//            (unsigned long long)bar0_phys);
//        printf("IRQ line: %u\n", irq_line);
    }
    else {
        printf("Failed to read BAR0 and IRQ line.\n");
        return;
    }
    printf("BAR0 physical = 0x%016llX, IRQ = %u\n",
              (unsigned long long)bar0_phys, irq_line);


       printf("DEVI_VENI = 0x%08X\n", base->pcfs.DEVI_VENI);





//    printf("Test: reading MBARL register...\n");
//    printf("MBARL = 0x%08X\n", base->pcfs.MBARL);

//    printf("Press Ctrl+C to exit.\n");
//    while (1) {}
}
