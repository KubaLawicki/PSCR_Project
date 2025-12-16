#pragma once
#include <stdint.h>
#include "tsi148_regs.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ============================================================
 * KANA£Y MASTER (OUTBOUND) - translacja PCI -> VME
 * ============================================================ */

/**
 * @brief Konfiguruje kana³ Master (Outbound Translation)
 * @param base WskaŸnik do mapy rejestrów TSI148
 * @param channel Numer kana³u (0-7)
 * @param pci_base_addr Adres bazowy w przestrzeni PCI (64-bit)
 * @param pci_bound_addr Adres koñcowy w przestrzeni PCI (64-bit)
 * @param vme_offset Offset translacji na magistralê VME (64-bit)
 * @param attributes Atrybuty kana³u (tryb adresowania VME, szerokoœæ danych, itp.)
 * @return 0 przy sukcesie, <0 przy b³êdzie
 */
int Tsi148_Setup_Master_Channel(
    volatile Tsi148_CRG_t* base,
    uint8_t channel,
    uint64_t pci_base_addr,
    uint64_t pci_bound_addr,
    uint64_t vme_offset,
    uint32_t attributes
);

/**
 * @brief Ustawia adres bazowy dla kana³u Master
 * @param base WskaŸnik do mapy rejestrów TSI148
 * @param channel Numer kana³u (0-7)
 * @param pci_addr Adres bazowy w przestrzeni PCI (64-bit)
 * @return 0 przy sukcesie, <0 przy b³êdzie
 */
int Tsi148_Set_Master_Base_Address(
    volatile Tsi148_CRG_t* base,
    uint8_t channel,
    uint64_t pci_addr
);

/**
 * @brief Ustawia granice obszaru Master
 * @param base WskaŸnik do mapy rejestrów TSI148
 * @param channel Numer kana³u (0-7)
 * @param pci_base Adres pocz¹tkowy (64-bit)
 * @param pci_bound Adres koñcowy (64-bit)
 * @return 0 przy sukcesie, <0 przy b³êdzie
 */
int Tsi148_Set_Master_Bounds(
    volatile Tsi148_CRG_t* base,
    uint8_t channel,
    uint64_t pci_base,
    uint64_t pci_bound
);

/**
 * @brief Ustawia offset translacji PCI->VME dla kana³u Master
 * @param base WskaŸnik do mapy rejestrów TSI148
 * @param channel Numer kana³u (0-7)
 * @param offset Offset translacji (64-bit)
 * @return 0 przy sukcesie, <0 przy b³êdzie
 */
int Tsi148_Set_Master_Translation_Offset(
    volatile Tsi148_CRG_t* base,
    uint8_t channel,
    uint64_t offset
);

/**
 * @brief Ustawia parametry kontrolne kana³u Master
 * @param base WskaŸnik do mapy rejestrów TSI148
 * @param channel Numer kana³u (0-7)
 * @param attributes Atrybuty (w³¹czenie kana³u, tryb VME, szerokoœæ danych)
 * @return 0 przy sukcesie, <0 przy b³êdzie
 */
int Tsi148_Set_Master_Attributes(
    volatile Tsi148_CRG_t* base,
    uint8_t channel,
    uint32_t attributes
);

/**
 * @brief W³¹cza kana³ Master
 * @param base WskaŸnik do mapy rejestrów TSI148
 * @param channel Numer kana³u (0-7)
 * @return 0 przy sukcesie, <0 przy b³êdzie
 */
int Tsi148_Enable_Master_Channel(
    volatile Tsi148_CRG_t* base,
    uint8_t channel
);

/**
 * @brief Wy³¹cza kana³ Master
 * @param base WskaŸnik do mapy rejestrów TSI148
 * @param channel Numer kana³u (0-7)
 * @return 0 przy sukcesie, <0 przy b³êdzie
 */
int Tsi148_Disable_Master_Channel(
    volatile Tsi148_CRG_t* base,
    uint8_t channel
);

/* ============================================================
 * KANA£Y SLAVE (INBOUND) - translacja VME -> PCI
 * ============================================================ */

/**
 * @brief Konfiguruje kana³ Slave (Inbound Translation)
 * @param base WskaŸnik do mapy rejestrów TSI148
 * @param channel Numer kana³u (0-7)
 * @param vme_base_addr Adres bazowy w przestrzeni VME (64-bit)
 * @param vme_bound_addr Adres koñcowy w przestrzeni VME (64-bit)
 * @param pci_offset Offset translacji na magistralê PCI (64-bit)
 * @param attributes Atrybuty kana³u
 * @return 0 przy sukcesie, <0 przy b³êdzie
 */
int Tsi148_Setup_Slave_Channel(
    volatile Tsi148_CRG_t* base,
    uint8_t channel,
    uint64_t vme_base_addr,
    uint64_t vme_bound_addr,
    uint64_t pci_offset,
    uint32_t attributes
);

/**
 * @brief Ustawia adres bazowy dla kana³u Slave
 * @param base WskaŸnik do mapy rejestrów TSI148
 * @param channel Numer kana³u (0-7)
 * @param vme_addr Adres bazowy w przestrzeni VME (64-bit)
 * @return 0 przy sukcesie, <0 przy b³êdzie
 */
int Tsi148_Set_Slave_Base_Address(
    volatile Tsi148_CRG_t* base,
    uint8_t channel,
    uint64_t vme_addr
);

/**
 * @brief Ustawia granice obszaru Slave
 * @param base WskaŸnik do mapy rejestrów TSI148
 * @param channel Numer kana³u (0-7)
 * @param vme_base Adres pocz¹tkowy VME (64-bit)
 * @param vme_bound Adres koñcowy VME (64-bit)
 * @return 0 przy sukcesie, <0 przy b³êdzie
 */
int Tsi148_Set_Slave_Bounds(
    volatile Tsi148_CRG_t* base,
    uint8_t channel,
    uint64_t vme_base,
    uint64_t vme_bound
);

/**
 * @brief Ustawia offset translacji VME->PCI dla kana³u Slave
 * @param base WskaŸnik do mapy rejestrów TSI148
 * @param channel Numer kana³u (0-7)
 * @param offset Offset translacji (64-bit)
 * @return 0 przy sukcesie, <0 przy b³êdzie
 */
int Tsi148_Set_Slave_Translation_Offset(
    volatile Tsi148_CRG_t* base,
    uint8_t channel,
    uint64_t offset
);

/**
 * @brief Ustawia parametry kontrolne kana³u Slave
 * @param base WskaŸnik do mapy rejestrów TSI148
 * @param channel Numer kana³u (0-7)
 * @param attributes Atrybuty (w³¹czenie kana³u, tryb VME, itp.)
 * @return 0 przy sukcesie, <0 przy b³êdzie
 */
int Tsi148_Set_Slave_Attributes(
    volatile Tsi148_CRG_t* base,
    uint8_t channel,
    uint32_t attributes
);

/**
 * @brief W³¹cza kana³ Slave
 * @param base WskaŸnik do mapy rejestrów TSI148
 * @param channel Numer kana³u (0-7)
 * @return 0 przy sukcesie, <0 przy b³êdzie
 */
int Tsi148_Enable_Slave_Channel(
    volatile Tsi148_CRG_t* base,
    uint8_t channel
);

/**
 * @brief Wy³¹cza kana³ Slave
 * @param base WskaŸnik do mapy rejestrów TSI148
 * @param channel Numer kana³u (0-7)
 * @return 0 przy sukcesie, <0 przy b³êdzie
 */
int Tsi148_Disable_Slave_Channel(
    volatile Tsi148_CRG_t* base,
    uint8_t channel
);

/* ============================================================
 * DEFINICJE BITÓW DLA ATRYBUTÓW
 * ============================================================ */

/* Bity dla OTAT (Outbound Translation Attributes) */
#define TSI148_OTAT_EN          (1U << 31)  /* Enable */
#define TSI148_OTAT_MRPFD       (1U << 18)  /* Prefetch Disable */

/* VME Address Modes dla OTAT */
#define TSI148_OTAT_AMODE_A16   (0U << 0)   /* A16 */
#define TSI148_OTAT_AMODE_A24   (1U << 0)   /* A24 */
#define TSI148_OTAT_AMODE_A32   (2U << 0)   /* A32 */
#define TSI148_OTAT_AMODE_A64   (4U << 0)   /* A64 */
#define TSI148_OTAT_AMODE_CRCSR (5U << 0)   /* CR/CSR */
#define TSI148_OTAT_AMODE_USER1 (8U << 0)   /* User1 */
#define TSI148_OTAT_AMODE_USER2 (9U << 0)   /* User2 */

/* Data Width dla OTAT */
#define TSI148_OTAT_DBW_16      (0U << 6)   /* D16 */
#define TSI148_OTAT_DBW_32      (1U << 6)   /* D32 */

/* Supervisor/User Mode dla OTAT */
#define TSI148_OTAT_SUP         (1U << 12)  /* Supervisor */
#define TSI148_OTAT_USER        (0U << 12)  /* User */

/* Program/Data dla OTAT */
#define TSI148_OTAT_PGM         (1U << 14)  /* Program */
#define TSI148_OTAT_DATA        (0U << 14)  /* Data */

/* Bity dla ITAT (Inbound Translation Attributes) */
#define TSI148_ITAT_EN          (1U << 31)  /* Enable */
#define TSI148_ITAT_TH          (1U << 18)  /* Prefetch Threshold */

/* VME Address Modes dla ITAT */
#define TSI148_ITAT_AMODE_A16   (0U << 0)   /* A16 */
#define TSI148_ITAT_AMODE_A24   (1U << 0)   /* A24 */
#define TSI148_ITAT_AMODE_A32   (2U << 0)   /* A32 */
#define TSI148_ITAT_AMODE_A64   (4U << 0)   /* A64 */

/* Supervisor/User Mode dla ITAT */
#define TSI148_ITAT_SUP         (1U << 12)  /* Supervisor */
#define TSI148_ITAT_USER        (0U << 12)  /* User */

/* Program/Data dla ITAT */
#define TSI148_ITAT_PGM         (1U << 14)  /* Program */
#define TSI148_ITAT_DATA        (0U << 14)  /* Data */

#ifdef __cplusplus
}
#endif
