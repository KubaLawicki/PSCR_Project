#include <stdio.h>
#include <stdint.h>
#include "tsi148_pci.h"
#include "vme_channels_v2.h"  // Twój plik nagłówkowy
#include "test_1.h"

extern volatile Tsi148_CRG_t* base;

int main(void)
{
    printf("========================================\n");
    printf("TSI148 VME Master Channel Configuration\n");
    printf("========================================\n\n");
    
    // 1. Inicjalizacja TSI148
    printf("Step 1: Initializing TSI148...\n");
    base = Tsi148_PCI_Device_Test();
    if (!base) {
        printf("ERROR: TSI148 initialization failed!\n");
        return -1;
    }
    printf("✓ TSI148 initialized successfully\n\n");
    
    // 2. Wyświetl informacje o urządzeniu
    Tsi148_print_VENI_DEVI(base);
    printf("\n");
    
    // 3. Konfiguracja Master Channel 0
    printf("Step 2: Configuring Master Channel 0...\n");
    printf("Requirements:\n");
    printf("  - Address space: A16 (16-bit addressing)\n");
    printf("  - Data width: D16 (16-bit data bus)\n");
    printf("  - Mode: Supervisor\n");
    printf("  - Access type: Data (not program)\n\n");
    
    // Parametry dla Master channel
    uint64_t pci_base_addr = 0x80000000ULL;   // Adres bazowy w PCI
    uint64_t pci_bound_addr = 0x8000FFFFULL;  // 64 KB dla A16 (0xFFFF)
    uint64_t vme_offset = 0x00000000ULL;      // 1:1 mapping do VME
    
    // Atrybuty zgodnie z wymaganiami
    uint32_t master_attributes = 
        TSI148_OTAT_EN |         // Enable channel
        TSI148_OTAT_AMODE_A16 |  // A16 address space
        TSI148_OTAT_DBW_16 |     // D16 data width (16-bit)
        TSI148_OTAT_SUP |        // Supervisor mode
        TSI148_OTAT_DATA;        // Data access (not program)
    
    // Wywołanie funkcji konfigurującej Master channel
    int result = Tsi148_Setup_Master_Channel(
        base,
        0,                  // Channel 0
        pci_base_addr,      // PCI base
        pci_bound_addr,     // PCI bound
        vme_offset,         // VME offset
        master_attributes   // Attributes
    );
    
    if (result != 0) {
        printf("\n✗ ERROR: Master channel configuration failed!\n");
        return -1;
    }
    
    printf("\n✓ Master Channel 0 configured successfully!\n\n");
    
    // 4. Weryfikacja - odczyt rejestrów Master 0
    printf("Step 3: Verification - Reading Master 0 Registers...\n");
    printf("==========================================\n");
    
    volatile Tsi148_Outbound_t* ot0 = &base->lcsr.OT[0];
    
    printf("OTSAU (Source Address Upper):  0x%08X\n", ot0->OTSAU);
    printf("OTSAL (Source Address Lower):  0x%08X\n", ot0->OTSAL);
    printf("OTEAU (Ending Address Upper):  0x%08X\n", ot0->OTEAU);
    printf("OTEAL (Ending Address Lower):  0x%08X\n", ot0->OTEAL);
    printf("OTOFU (Offset Upper):          0x%08X\n", ot0->OTOFU);
    printf("OTOFL (Offset Lower):          0x%08X\n", ot0->OTOFL);
    printf("OTBS  (Byte Swap):             0x%08X\n", ot0->OTBS);
    printf("OTAT  (Attributes):            0x%08X\n", ot0->OTAT);
    
    // Dekodowanie OTAT
    printf("\nOTAT Bit Decode:\n");
    printf("  [31]    EN (Enable):         %s\n", 
           (ot0->OTAT & TSI148_OTAT_EN) ? "ENABLED" : "DISABLED");
    printf("  [3:0]   AMODE:               ");
    uint32_t amode = ot0->OTAT & 0xF;
    switch(amode) {
        case 0: printf("A16\n"); break;
        case 1: printf("A24\n"); break;
        case 2: printf("A32\n"); break;
        case 4: printf("A64\n"); break;
        default: printf("Unknown (0x%X)\n", amode); break;
    }
    printf("  [6]     DBW (Data Width):    %s\n",
           (ot0->OTAT & TSI148_OTAT_DBW_32) ? "D32 (32-bit)" : "D16 (16-bit)");
    printf("  [12]    SUP (Supervisor):    %s\n",
           (ot0->OTAT & TSI148_OTAT_SUP) ? "Supervisor" : "User");
    printf("  [14]    PGM (Program/Data):  %s\n",
           (ot0->OTAT & TSI148_OTAT_PGM) ? "Program" : "Data");
    
    // 5. Memory Mapping Info
    printf("\n==========================================\n");
    printf("Memory Mapping:\n");
    printf("==========================================\n");
    printf("PCI Address Range:  0x%08llX - 0x%08llX\n", 
           (unsigned long long)pci_base_addr,
           (unsigned long long)pci_bound_addr);
    printf("VME Address Range:  0x0000 - 0xFFFF (A16)\n");
    printf("Size:               64 KB (0x10000 bytes)\n");
    printf("\nAddress Translation:\n");
    printf("  PCI 0x%08llX  →  VME 0x0000\n", 
           (unsigned long long)pci_base_addr);
    printf("  PCI 0x%08llX  →  VME 0xFFFF\n", 
           (unsigned long long)pci_bound_addr);
    
    printf("\n==========================================\n");
    printf("Configuration Complete!\n");
    printf("==========================================\n");
    printf("\nMaster Channel 0 is now ready for VME communication.\n");
    printf("To access VME device at address 0xXXXX:\n");
    printf("  Use PCI address: 0x%08llX + 0xXXXX\n",
           (unsigned long long)pci_base_addr);
    
    return 0;
}

/*
## Co ten kod robi:

1. **Inicjalizuje TSI148** - wywołuje funkcję z pierwszej grupy
2. **Konfiguruje Master Channel 0** z wymaganiami:
   - ✅ A16 (przestrzeń adresowa 16-bit)
   - ✅ D16 (szerokość szyny danych 16-bit)
   - ✅ Supervisor mode
   - ✅ Data access (nie program)
3. **Weryfikuje konfigurację** - odczytuje i wyświetla rejestry
4. **Dekoduje bity OTAT** - pokazuje co zostało ustawione
5. **Pokazuje memory mapping** - jak adresy PCI mapują się na VME

## Oczekiwany output:
```
========================================
TSI148 VME Master Channel Configuration
========================================

Step 1: Initializing TSI148...
Found device at bus 0, dev_func 0
TSI148: mapped BAR0 at virtual address 0x... (size: 4096 bytes)
✓ TSI148 initialized successfully

=== TSI148 IDENTIFICATION ===
DEVI_VENI register: 0x01480148
Vendor ID (VENI): 0x10E3
Device ID (DEVI): 0x0148
==============================

Step 2: Configuring Master Channel 0...
Requirements:
  - Address space: A16 (16-bit addressing)
  - Data width: D16 (16-bit data bus)
  - Mode: Supervisor
  - Access type: Data (not program)

Master channel 0 configured:
  PCI range: 0x0000000080000000 - 0x000000008000FFFF
  VME offset: 0x0000000000000000
  Attributes: 0x80001000 (ENABLED)

✓ Master Channel 0 configured successfully!

Step 3: Verification - Reading Master 0 Registers...
==========================================
OTSAU: 0x00000000
OTSAL: 0x80000000
OTEAU: 0x00000000
OTEAL: 0x8000FFFF
OTOFU: 0x00000000
OTOFL: 0x00000000
OTBS:  0x00000000
OTAT:  0x80001000

OTAT Bit Decode:
  [31]    EN (Enable):         ENABLED
  [3:0]   AMODE:               A16
  [6]     DBW (Data Width):    D16 (16-bit)
  [12]    SUP (Supervisor):    Supervisor
  [14]    PGM (Program/Data):  Data

==========================================
Memory Mapping:
==========================================
PCI Address Range:  0x80000000 - 0x8000FFFF
VME Address Range:  0x0000 - 0xFFFF (A16)
Size:               64 KB (0x10000 bytes)

Address Translation:
  PCI 0x80000000  →  VME 0x0000
  PCI 0x8000FFFF  →  VME 0xFFFF

==========================================
Configuration Complete!
==========================================

Master Channel 0 is now ready for VME communication.
*/