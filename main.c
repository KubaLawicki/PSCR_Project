#include "tsi148_pci.h"
#include <stdio.h>
#include "test_1.h"
volatile Tsi148_CRG_t* base;
int main(void)
{
    Tsi148_PCI_Device_Test();
    if (!base) {
        printf("TSI148 init failed.\n");
        return -1;
    }
    /* Nowy plik korzysta z wirtualnego adresu base */
    printf("Tera\n");
    Tsi148_print_VENI_DEVI(base);

    return 0;
}
