#include "tsi148_pci.h"
#include <stdio.h>
#include "test_1.h"
#include "master_test.h"


volatile Tsi148_CRG_t* base;
int main(void)
{
	printf("krzak : %d \n ", EN_BIT );

    Tsi148_PCI_Device_Test();
    if (!base) {
        printf("TSI148 init failed.\n");
        return -1;
    }
    /* Nowy plik korzysta z wirtualnego adresu base */
    printf("Tera\n");
    Tsi148_print_VENI_DEVI(base);
    unsigned int OTAT_VAL = ADMODE_A16 | PGM | SUP | DBW_16 | TM_SCT | eSSTM_160 | PFS_2 | MRPFD_BIT | EN_BIT;
    uint32_t attributeReggister = OTAT_VAL;
    printf("VME test %X: ", attributeReggister);
    fun1(0,START_UPPER,START_LOWER);
    fun2(0,END_UPPER,END_LOWER);
    fun3(0,TRANSLATION_OFFSET_UPPER,TRANSLATION_OFFSET_LOWER);
    fun4(1,attributeReggister);
    return 0;
}
