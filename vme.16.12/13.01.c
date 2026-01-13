#include "vme_channels_v2.h"
#include <stdio.h>

/* ============================================================
 * HELPER FUNCTIONS
  * ============================================================ */

  static int validate_master_channel(uint8_t channel)
  {
          if (channel > 7) {
                      printf("ERROR: Invalid Master channel %u (must be 0-7)\n", channel);
                              return -1;
          }
              return 0;
  }

  static int validate_slave_channel(uint8_t channel)
  {
          if (channel > 7) {
                      printf("ERROR: Invalid Slave channel %u (must be 0-7)\n", channel);
                              return -1;
          }
              return 0;
  }

  static int validate_base_pointer(volatile Tsi148_CRG_t* base)
  {
          if (!base) {
                      printf("ERROR: TSI148 base pointer is NULL\n");
                              return -1;
          }
              return 0;
  }

  /* ============================================================
   * MASTER CHANNEL (OUTBOUND) IMPLEMENTATION
    * ============================================================ */

    int Tsi148_Setup_Master_Channel(
            volatile Tsi148_CRG_t* base,
                uint8_t channel,
                    uint64_t pci_base_addr,
                        uint64_t pci_bound_addr,
                            uint64_t vme_offset,
                                uint32_t attributes)
                                {
                                        if (validate_base_pointer(base) != 0) return -1;
                                            if (validate_master_channel(channel) != 0) return -1;

                                                if (pci_bound_addr <= pci_base_addr) {
                                                            printf("ERROR: Master channel %u - bound address must be > base address\n", channel);
                                                                    return -1;
                                                }

                                                    volatile Tsi148_Outbound_t* ot = &base->lcsr.OT[channel];

                                                        /* First disable the channel */
                                                            ot->OTAT = attributes & ~TSI148_OTAT_EN;

                                                                /* Set PCI base address */
                                                                    ot->OTSAU = (uint32_t)(pci_base_addr >> 32);
                                                                        ot->OTSAL = (uint32_t)(pci_base_addr & 0xFFFFFFFFUL);

                                                                            /* Set PCI bound address */
                                                                                ot->OTEAU = (uint32_t)(pci_bound_addr >> 32);
                                                                                    ot->OTEAL = (uint32_t)(pci_bound_addr & 0xFFFFFFFFUL);

                                                                                        /* Set VME translation offset */
                                                                                            ot->OTOFU = (uint32_t)(vme_offset >> 32);
                                                                                                ot->OTOFL = (uint32_t)(vme_offset & 0xFFFFFFFFUL);

                                                                                                    /* Set attributes (enable if EN bit is set) */
                                                                                                        ot->OTAT = attributes;

                                                                                                            printf("Master channel %u configured:\n", channel);
                                                                                                                printf("  PCI range: 0x%016llX - 0x%016llX\n",
                                                                                                                           (unsigned long long)pci_base_addr,
                                                                                                                                      (unsigned long long)pci_bound_addr);
                                                                                                                                          printf("  VME offset: 0x%016llX\n", (unsigned long long)vme_offset);
                                                                                                                                              printf("  Attributes: 0x%08X %s\n", attributes,
                                                                                                                                                         (attributes & TSI148_OTAT_EN) ? "(ENABLED)" : "(DISABLED)");

                                                                                                                                                             return 0;
                                }

                                int Tsi148_Set_Master_Base_Address(
                                        volatile Tsi148_CRG_t* base,
                                            uint8_t channel,
                                                uint64_t pci_addr)
                                                {
                                                        if (validate_base_pointer(base) != 0) return -1;
                                                            if (validate_master_channel(channel) != 0) return -1;

                                                                volatile Tsi148_Outbound_t* ot = &base->lcsr.OT[channel];

                                                                    ot->OTSAU = (uint32_t)(pci_addr >> 32);
                                                                        ot->OTSAL = (uint32_t)(pci_addr & 0xFFFFFFFFUL);

                                                                            printf("Master channel %u base address set to 0x%016llX\n",
                                                                                       channel, (unsigned long long)pci_addr);

                                                                                           return 0;
                                                }

                                                int Tsi148_Set_Master_Bounds(
                                                        volatile Tsi148_CRG_t* base,
                                                            uint8_t channel,
                                                                uint64_t pci_base,
                                                                    uint64_t pci_bound)
                                                                    {
                                                                            if (validate_base_pointer(base) != 0) return -1;
                                                                                if (validate_master_channel(channel) != 0) return -1;

                                                                                    if (pci_bound <= pci_base) {
                                                                                                printf("ERROR: Master channel %u - bound address must be > base address\n", channel);
                                                                                                        return -1;
                                                                                    }

                                                                                        volatile Tsi148_Outbound_t* ot = &base->lcsr.OT[channel];

                                                                                            ot->OTSAU = (uint32_t)(pci_base >> 32);
                                                                                                ot->OTSAL = (uint32_t)(pci_base & 0xFFFFFFFFUL);
                                                                                                    ot->OTEAU = (uint32_t)(pci_bound >> 32);
                                                                                                        ot->OTEAL = (uint32_t)(pci_bound & 0xFFFFFFFFUL);

                                                                                                            printf("Master channel %u bounds set: 0x%016llX - 0x%016llX\n",
                                                                                                                       channel,
                                                                                                                                  (unsigned long long)pci_base,
                                                                                                                                             (unsigned long long)pci_bound);

                                                                                                                                                 return 0;
                                                                    }

                                                                    int Tsi148_Set_Master_Translation_Offset(
                                                                            volatile Tsi148_CRG_t* base,
                                                                                uint8_t channel,
                                                                                    uint64_t offset)
                                                                                    {
                                                                                            if (validate_base_pointer(base) != 0) return -1;
                                                                                                if (validate_master_channel(channel) != 0) return -1;

                                                                                                    volatile Tsi148_Outbound_t* ot = &base->lcsr.OT[channel];

                                                                                                        ot->OTOFU = (uint32_t)(offset >> 32);
                                                                                                            ot->OTOFL = (uint32_t)(offset & 0xFFFFFFFFUL);

                                                                                                                printf("Master channel %u translation offset set to 0x%016llX\n",
                                                                                                                           channel, (unsigned long long)offset);

                                                                                                                               return 0;
                                                                                    }

                                                                                    int Tsi148_Set_Master_Attributes(
                                                                                            volatile Tsi148_CRG_t* base,
                                                                                                uint8_t channel,
                                                                                                    uint32_t attributes)
                                                                                                    {
                                                                                                            if (validate_base_pointer(base) != 0) return -1;
                                                                                                                if (validate_master_channel(channel) != 0) return -1;

                                                                                                                    volatile Tsi148_Outbound_t* ot = &base->lcsr.OT[channel];

                                                                                                                        ot->OTAT = attributes;

                                                                                                                            printf("Master channel %u attributes set to 0x%08X %s\n",
                                                                                                                                       channel, attributes,
                                                                                                                                                  (attributes & TSI148_OTAT_EN) ? "(ENABLED)" : "(DISABLED)");

                                                                                                                                                      return 0;
                                                                                                    }

                                                                                                    int Tsi148_Enable_Master_Channel(
                                                                                                            volatile Tsi148_CRG_t* base,
                                                                                                                uint8_t channel)
                                                                                                                {
                                                                                                                        if (validate_base_pointer(base) != 0) return -1;
                                                                                                                            if (validate_master_channel(channel) != 0) return -1;

                                                                                                                                volatile Tsi148_Outbound_t* ot = &base->lcsr.OT[channel];

                                                                                                                                    ot->OTAT |= TSI148_OTAT_EN;

                                                                                                                                        printf("Master channel %u ENABLED\n", channel);

                                                                                                                                            return 0;
                                                                                                                }

                                                                                                                int Tsi148_Disable_Master_Channel(
                                                                                                                        volatile Tsi148_CRG_t* base,
                                                                                                                            uint8_t channel)
                                                                                                                            {
                                                                                                                                    if (validate_base_pointer(base) != 0) return -1;
                                                                                                                                        if (validate_master_channel(channel) != 0) return -1;

                                                                                                                                            volatile Tsi148_Outbound_t* ot = &base->lcsr.OT[channel];

                                                                                                                                                ot->OTAT &= ~TSI148_OTAT_EN;

                                                                                                                                                    printf("Master channel %u DISABLED\n", channel);

                                                                                                                                                        return 0;
                                                                                                                            }

                                                                                                                            /* ============================================================
                                                                                                                             * SLAVE CHANNEL (INBOUND) IMPLEMENTATION
                                                                                                                              * ============================================================ */

                                                                                                                              int Tsi148_Setup_Slave_Channel(
                                                                                                                                      volatile Tsi148_CRG_t* base,
                                                                                                                                          uint8_t channel,
                                                                                                                                              uint64_t vme_base_addr,
                                                                                                                                                  uint64_t vme_bound_addr,
                                                                                                                                                      uint64_t pci_offset,
                                                                                                                                                          uint32_t attributes)
                                                                                                                                                          {
                                                                                                                                                                  if (validate_base_pointer(base) != 0) return -1;
                                                                                                                                                                      if (validate_slave_channel(channel) != 0) return -1;

                                                                                                                                                                          if (vme_bound_addr <= vme_base_addr) {
                                                                                                                                                                                      printf("ERROR: Slave channel %u - bound address must be > base address\n", channel);
                                                                                                                                                                                              return -1;
                                                                                                                                                                          }

                                                                                                                                                                              volatile Tsi148_Inbound_t* it = &base->lcsr.IT[channel];

                                                                                                                                                                                  /* First disable the channel */
                                                                                                                                                                                      it->ITAT = attributes & ~TSI148_ITAT_EN;

                                                                                                                                                                                          /* Set VME base address */
                                                                                                                                                                                              it->ITSAU = (uint32_t)(vme_base_addr >> 32);
                                                                                                                                                                                                  it->ITSAL = (uint32_t)(vme_base_addr & 0xFFFFFFFFUL);

                                                                                                                                                                                                      /* Set VME bound address */
                                                                                                                                                                                                          it->ITEAU = (uint32_t)(vme_bound_addr >> 32);
                                                                                                                                                                                                              it->ITEAL = (uint32_t)(vme_bound_addr & 0xFFFFFFFFUL);

                                                                                                                                                                                                                  /* Set PCI translation offset */
                                                                                                                                                                                                                      it->ITOFU = (uint32_t)(pci_offset >> 32);
                                                                                                                                                                                                                          it->ITOFL = (uint32_t)(pci_offset & 0xFFFFFFFFUL);

                                                                                                                                                                                                                              /* Set attributes (enable if EN bit is set) */
                                                                                                                                                                                                                                  it->ITAT = attributes;

                                                                                                                                                                                                                                      printf("Slave channel %u configured:\n", channel);
                                                                                                                                                                                                                                          printf("  VME range: 0x%016llX - 0x%016llX\n",
                                                                                                                                                                                                                                                     (unsigned long long)vme_base_addr,
                                                                                                                                                                                                                                                                (unsigned long long)vme_bound_addr);
                                                                                                                                                                                                                                                                    printf("  PCI offset: 0x%016llX\n", (unsigned long long)pci_offset);
                                                                                                                                                                                                                                                                        printf("  Attributes: 0x%08X %s\n", attributes,
                                                                                                                                                                                                                                                                                   (attributes & TSI148_ITAT_EN) ? "(ENABLED)" : "(DISABLED)");

                                                                                                                                                                                                                                                                                       return 0;
                                                                                                                                                          }

                                                                                                                                                          int Tsi148_Set_Slave_Base_Address(
                                                                                                                                                                  volatile Tsi148_CRG_t* base,
                                                                                                                                                                      uint8_t channel,
                                                                                                                                                                          uint64_t vme_addr)
                                                                                                                                                                          {
                                                                                                                                                                                  if (validate_base_pointer(base) != 0) return -1;
                                                                                                                                                                                      if (validate_slave_channel(channel) != 0) return -1;

                                                                                                                                                                                          volatile Tsi148_Inbound_t* it = &base->lcsr.IT[channel];

                                                                                                                                                                                              it->ITSAU = (uint32_t)(vme_addr >> 32);
                                                                                                                                                                                                  it->ITSAL = (uint32_t)(vme_addr & 0xFFFFFFFFUL);

                                                                                                                                                                                                      printf("Slave channel %u base address set to 0x%016llX\n",
                                                                                                                                                                                                                 channel, (unsigned long long)vme_addr);

                                                                                                                                                                                                                     return 0;
                                                                                                                                                                          }

                                                                                                                                                                          int Tsi148_Set_Slave_Bounds(
                                                                                                                                                                                  volatile Tsi148_CRG_t* base,
                                                                                                                                                                                      uint8_t channel,
                                                                                                                                                                                          uint64_t vme_base,
                                                                                                                                                                                              uint64_t vme_bound)
                                                                                                                                                                                              {
                                                                                                                                                                                                      if (validate_base_pointer(base) != 0) return -1;
                                                                                                                                                                                                          if (validate_slave_channel(channel) != 0) return -1;

                                                                                                                                                                                                              if (vme_bound <= vme_base) {
                                                                                                                                                                                                                          printf("ERROR: Slave channel %u - bound address must be > base address\n", channel);
                                                                                                                                                                                                                                  return -1;
                                                                                                                                                                                                              }

                                                                                                                                                                                                                  volatile Tsi148_Inbound_t* it = &base->lcsr.IT[channel];

                                                                                                                                                                                                                      it->ITSAU = (uint32_t)(vme_base >> 32);
                                                                                                                                                                                                                          it->ITSAL = (uint32_t)(vme_base & 0xFFFFFFFFUL);
                                                                                                                                                                                                                              it->ITEAU = (uint32_t)(vme_bound >> 32);
                                                                                                                                                                                                                                  it->ITEAL = (uint32_t)(vme_bound & 0xFFFFFFFFUL);

                                                                                                                                                                                                                                      printf("Slave channel %u bounds set: 0x%016llX - 0x%016llX\n",
                                                                                                                                                                                                                                                 channel,
                                                                                                                                                                                                                                                            (unsigned long long)vme_base,
                                                                                                                                                                                                                                                                       (unsigned long long)vme_bound);

                                                                                                                                                                                                                                                                           return 0;
                                                                                                                                                                                              }

                                                                                                                                                                                              int Tsi148_Set_Slave_Translation_Offset(
                                                                                                                                                                                                      volatile Tsi148_CRG_t* base,
                                                                                                                                                                                                          uint8_t channel,
                                                                                                                                                                                                              uint64_t offset)
                                                                                                                                                                                                              {
                                                                                                                                                                                                                      if (validate_base_pointer(base) != 0) return -1;
                                                                                                                                                                                                                          if (validate_slave_channel(channel) != 0) return -1;

                                                                                                                                                                                                                              volatile Tsi148_Inbound_t* it = &base->lcsr.IT[channel];

                                                                                                                                                                                                                                  it->ITOFU = (uint32_t)(offset >> 32);
                                                                                                                                                                                                                                      it->ITOFL = (uint32_t)(offset & 0xFFFFFFFFUL);

                                                                                                                                                                                                                                          printf("Slave channel %u translation offset set to 0x%016llX\n",
                                                                                                                                                                                                                                                     channel, (unsigned long long)offset);

                                                                                                                                                                                                                                                         return 0;
                                                                                                                                                                                                              }

                                                                                                                                                                                                              int Tsi148_Set_Slave_Attributes(
                                                                                                                                                                                                                      volatile Tsi148_CRG_t* base,
                                                                                                                                                                                                                          uint8_t channel,
                                                                                                                                                                                                                              uint32_t attributes)
                                                                                                                                                                                                                              {
                                                                                                                                                                                                                                      if (validate_base_pointer(base) != 0) return -1;
                                                                                                                                                                                                                                          if (validate_slave_channel(channel) != 0) return -1;

                                                                                                                                                                                                                                              volatile Tsi148_Inbound_t* it = &base->lcsr.IT[channel];

                                                                                                                                                                                                                                                  it->ITAT = attributes;

                                                                                                                                                                                                                                                      printf("Slave channel %u attributes set to 0x%08X %s\n",
                                                                                                                                                                                                                                                                 channel, attributes,
                                                                                                                                                                                                                                                                            (attributes & TSI148_ITAT_EN) ? "(ENABLED)" : "(DISABLED)");

                                                                                                                                                                                                                                                                                return 0;
                                                                                                                                                                                                                              }

                                                                                                                                                                                                                              int Tsi148_Enable_Slave_Channel(
                                                                                                                                                                                                                                      volatile Tsi148_CRG_t* base,
                                                                                                                                                                                                                                          uint8_t channel)
                                                                                                                                                                                                                                          {
                                                                                                                                                                                                                                                  if (validate_base_pointer(base) != 0) return -1;
                                                                                                                                                                                                                                                      if (validate_slave_channel(channel) != 0) return -1;

                                                                                                                                                                                                                                                          volatile Tsi148_Inbound_t* it = &base->lcsr.IT[channel];

                                                                                                                                                                                                                                                              it->ITAT |= TSI148_ITAT_EN;

                                                                                                                                                                                                                                                                  printf("Slave channel %u ENABLED\n", channel);

                                                                                                                                                                                                                                                                      return 0;
                                                                                                                                                                                                                                          }

                                                                                                                                                                                                                                          int Tsi148_Disable_Slave_Channel(
                                                                                                                                                                                                                                                  volatile Tsi148_CRG_t* base,
                                                                                                                                                                                                                                                      uint8_t channel)
                                                                                                                                                                                                                                                      {
                                                                                                                                                                                                                                                              if (validate_base_pointer(base) != 0) return -1;
                                                                                                                                                                                                                                                                  if (validate_slave_channel(channel) != 0) return -1;

                                                                                                                                                                                                                                                                      volatile Tsi148_Inbound_t* it = &base->lcsr.IT[channel];

                                                                                                                                                                                                                                                                          it->ITAT &= ~TSI148_ITAT_EN;

                                                                                                                                                                                                                                                                              printf("Slave channel %u DISABLED\n", channel);

                                                                                                                                                                                                                                                                                  return 0;
                                                                                                                                                                                                                                                      }
                                                                                                                                                                                                                                                      }
                                                                                                                                                                                                                                          )
                                                                                                                                                                                                                                          }
                                                                                                                                                                                                                              )
                                                                                                                                                                                                                              }
                                                                                                                                                                                                              )
                                                                                                                                                                                                              }
                                                                                                                                                                                              )
                                                                                                                                                                                                              }
                                                                                                                                                                                              }
                                                                                                                                                                          )
                                                                                                                                                                          }
                                                                                                                                                          )
                                                                                                                                                                          }
                                                                                                                                                          }
                                                                                                                              )
                                                                                                                            }
                                                                                                                )
                                                                                                                }
                                                                                                    )
                                                                                                    }
                                                                                    )
                                                                                    }
                                                                    )
                                                                                    }
                                                                    }
                                                )
                                                }
                                )
                                                }
                                }
    )
          }
  }
          }
  }
          }
  }