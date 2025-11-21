#ifndef TSI148_REGS_H
#define TSI148_REGS_H

#include <stdint.h>
#include <stddef.h>

/* ================= PCFS: 0x000..0x0FF (256 B) ================= */
typedef struct {
    volatile uint32_t DEVI_VENI;        /* 0x00 */
    volatile uint32_t STAT_CMMD;      /* 0x04 */
    volatile uint32_t CLAS_REVI;        /* 0x08 */
    volatile uint32_t HEAD_MLAT_CLSZ;   /* 0x0C */

    volatile uint32_t MBARL;            /* 0x10 */
    volatile uint32_t MBARU;            /* 0x14 */

    volatile uint32_t Reserved_0x18_to_0x28[5]; /* 0x18,1C,20,24,28 */

    volatile uint32_t SUBI_SUBV;        /* 0x2C */

    volatile uint32_t Reserved_0x30[1]; /* 0x30 */

    volatile uint32_t CAPP; /* 0x34: CAPP in [7:0] */


    volatile uint32_t Reserved_0x38[1]; /* 0x38 */

    volatile uint32_t MXLA_MNGN_INTP_INTL; /* 0x3C */

    volatile uint32_t PCIXCAP;          /* 0x40 */
    volatile uint32_t PCIXSTAT;         /* 0x44 */

    volatile uint32_t Reserved_0x48_to_0xFC[46]; /* 0x48..0xFC */
} Tsi148_PCFS_t; /* sizeof == 0x100 */

typedef struct {
    volatile uint32_t OTSAU;  /* Source Address Upper  */
    volatile uint32_t OTSAL;  /* Source Address Lower  */
    volatile uint32_t OTEAU;  /* Ending Address Upper  */
    volatile uint32_t OTEAL;  /* Ending Address Lower  */
    volatile uint32_t OTOFU;  /* Offset Upper          */
    volatile uint32_t OTOFL;  /* Offset Lower          */
    volatile uint32_t OTBS;   /* Byte Swap             */
    volatile uint32_t OTAT;   /* Attributes            */
} Tsi148_Outbound_t;

// Dodaj to obok Tsi148_Outbound_t
typedef struct {
    volatile uint32_t ITSAU; /* +0x00 Source Address Upper */
    volatile uint32_t ITSAL; /* +0x04 Source Address Lower */
    volatile uint32_t ITEAU; /* +0x08 Ending Address Upper */
    volatile uint32_t ITEAL; /* +0x0C Ending Address Lower */
    volatile uint32_t ITOFU; /* +0x10 Offset Upper */
    volatile uint32_t ITOFL; /* +0x14 Offset Lower */
    volatile uint32_t ITAT;  /* +0x1C Attributes */
    volatile uint32_t Reserved_IT;  /* +0x20 Pass Register */
} Tsi148_Inbound_t; /* sizeof == 0x24 (36 B) */

/* ================= LCSR: 0x100..0x5FF (1280 B) ================= */
/* Mapujemy znane rejestry i wstawiamy wype³nienia „padX”, by utrzymaæ offsety. */
typedef struct {
    Tsi148_Outbound_t OT[8]; 
    volatile uint32_t Reserved_0x200; // 1 rejestr. Koñczy siê na 0x203
    volatile uint32_t VIACK_regs[7]; // (7 * 4 B = 28 B). Koñczy siê na 0x21F

    /* 0x220..0x230 – Read-Modify-Write */
    volatile uint32_t RMWAU;            /* 0x220 */
    volatile uint32_t RMWAL;            /* 0x224 */
    volatile uint32_t RMWEN;            /* 0x228 */
    volatile uint32_t RMWC;             /* 0x22C */
    volatile uint32_t RMWS;             /* 0x230 */

    /* 0x234..0x240 – kontrola VME/PCI */
    volatile uint32_t VMCTRL;           /* 0x234 */
    volatile uint32_t VCTRL;            /* 0x238 */
    volatile uint32_t VSTAT;            /* 0x23C */
    volatile uint32_t PCSR;             /* 0x240 */

    volatile uint32_t Reserved_0x244_to_0x24C[3]; /* 0x244,0x248,0x24C */

    volatile uint32_t VMEFL;            /* 0x250 */

    volatile uint32_t Reserved_0x254_to_0x25C[3]; /* 0x254,0x258,0x25C */

    /* 0x260..0x268 – VME Exception */
    volatile uint32_t VEAU;             /* 0x260 */
    volatile uint32_t VEAL;             /* 0x264 */
    volatile uint32_t VEAT;             /* 0x268 */

    volatile uint32_t Reserved_0x26C;   /* 0x26C */

    /* 0x270..0x280 – PCI/X Error Diagnostic */
    volatile uint32_t EDPAU;            /* 0x270 */
    volatile uint32_t EDPAL;            /* 0x274 */
    volatile uint32_t EDPXA;            /* 0x278 */
    volatile uint32_t EDPXS;            /* 0x27C */
    volatile uint32_t EDPAT;            /* 0x280 */

    volatile uint32_t Reserved_0x284_to_0x2FF[31]; /* 0x284..0x2FF */

    /* 0x300..0x3F8 – Inbound Windows (surowe dwordy, 63 szt.) */
    Tsi148_Inbound_t IT[8]; /* 0x300..0x3F8 */

    /* 0x400..0x42C – bazy GCSR/CRG/CR/CSR/LM */
    volatile uint32_t GBAU;             /* 0x400 */
    volatile uint32_t GBAL;             /* 0x404 */
    volatile uint32_t GCSRAT;           /* 0x408 */
    volatile uint32_t CBAU;             /* 0x40C */
    volatile uint32_t CBAL;             /* 0x410 */
    volatile uint32_t CRGAT;            /* 0x414 */
    volatile uint32_t CROU;             /* 0x418 */
    volatile uint32_t CROL;             /* 0x41C */
    volatile uint32_t CRAT;             /* 0x420 */

    volatile uint32_t LMBAU;            /* 0x424 */
    volatile uint32_t LMBAL;            /* 0x428 */
    volatile uint32_t LMAT;             /* 0x42C */

    /* 0x430..0x45C – timery/przerwania */
    volatile uint32_t BCU64;            /* 0x430 */
    volatile uint32_t BCL64;            /* 0x434 */
    volatile uint32_t BPGTR;            /* 0x438 */
    volatile uint32_t BPCTR;            /* 0x43C */
    volatile uint32_t VICR;             /* 0x440 */
    volatile uint32_t Reserved_0x444;   /* 0x444 */
    volatile uint32_t INTEN;            /* 0x448 */
    volatile uint32_t INTEO;            /* 0x44C */
    volatile uint32_t INTS;             /* 0x450 */
    volatile uint32_t INTC;             /* 0x454 */
    volatile uint32_t INTM1;            /* 0x458 */
    volatile uint32_t INTM2;            /* 0x45C */

    /* 0x460..0x4FF – zarezerwowane */
    volatile uint32_t Reserved_0x460_to_0x4FF[40];

    /* 0x500..0x544 – DMA0 */
    volatile uint32_t DCTL0;            /* 0x500 */
    volatile uint32_t DSTA0;            /* 0x504 */
    volatile uint32_t DCSAU0;           /* 0x508 */
    volatile uint32_t DCSAL0;           /* 0x50C */
    volatile uint32_t DCDAU0;           /* 0x510 */
    volatile uint32_t DCDAL0;           /* 0x514 */
    volatile uint32_t DCLAU0;           /* 0x518 */
    volatile uint32_t DCLAL0;           /* 0x51C */
    volatile uint32_t DSAU0;            /* 0x520 */
    volatile uint32_t DSAL0;            /* 0x524 */
    volatile uint32_t DDAU0;            /* 0x528 */
    volatile uint32_t DDAL0;            /* 0x52C */
    volatile uint32_t DSAT0;            /* 0x530 */
    volatile uint32_t DDAT0;            /* 0x534 */
    volatile uint32_t DNLAU0;           /* 0x538 */
    volatile uint32_t DNLAL0;           /* 0x53C */
    volatile uint32_t DCNT0;            /* 0x540 */
    volatile uint32_t DDBS0;            /* 0x544 */

    volatile uint32_t Reserved_0x548_to_0x57C[14];

    /* 0x580..0x5C4 – DMA1 */
    volatile uint32_t DCTL1;            /* 0x580 */
    volatile uint32_t DSTA1;            /* 0x584 */
    volatile uint32_t DCSAU1;           /* 0x588 */
    volatile uint32_t DCSAL1;           /* 0x58C */
    volatile uint32_t DCDAU1;           /* 0x590 */
    volatile uint32_t DCDAL1;           /* 0x594 */
    volatile uint32_t DCLAU1;           /* 0x598 */
    volatile uint32_t DCLAL1;           /* 0x59C */
    volatile uint32_t DSAU1;            /* 0x5A0 */
    volatile uint32_t DSAL1;            /* 0x5A4 */
    volatile uint32_t DDAU1;            /* 0x5A8 */
    volatile uint32_t DDAL1;            /* 0x5AC */
    volatile uint32_t DSAT1;            /* 0x5B0 */
    volatile uint32_t DDAT1;            /* 0x5B4 */
    volatile uint32_t DNLAU1;           /* 0x5B8 */
    volatile uint32_t DNLAL1;           /* 0x5BC */
    volatile uint32_t DCNT1;            /* 0x5C0 */
    volatile uint32_t DDBS1;            /* 0x5C4 */

    volatile uint32_t Reserved_0x5C8_to_0x5FC[14];
} Tsi148_LCSR_t; /* sizeof == 0x500 */

/* ================= GCSR: 0x600..0x61F (32 B) ================= */
typedef struct {
    volatile uint32_t DEVI_VENI;     /* 0x600 */
    volatile uint32_t GCTRL_GA_REVID;   /* 0x604 */
    volatile uint32_t SEMAPHORE0_3;     /* 0x608 */
    volatile uint32_t SEMAPHORE4_7;     /* 0x60C */
    volatile uint32_t MBOX0;            /* 0x610 */
    volatile uint32_t MBOX1;            /* 0x614 */
    volatile uint32_t MBOX2;            /* 0x618 */
    volatile uint32_t MBOX3;            /* 0x61C */
} Tsi148_GCSR_t; /* sizeof == 0x20 */

/* ================= CSR: 0xFF4..0xFFF (12 B) ================= */
typedef struct {
    volatile uint32_t CSRBCR;           /* 0xFF4 */
    volatile uint32_t CSRBSR;           /* 0xFF8 */
    volatile uint32_t CBAR;             /* 0xFFC */
} Tsi148_CSR_t;  /* sizeof == 0x0C */

/* ================= Ca³a przestrzeñ CRG (4 KB) ================= */
typedef struct {
    Tsi148_PCFS_t pcfs;                 /* 0x000..0x0FF */
    Tsi148_LCSR_t lcsr;                 /* 0x100..0x5FF */
    Tsi148_GCSR_t gcsr;                 /* 0x600..0x61F */
    volatile uint32_t Reserved_to_CSR[629]; /* 0x620..0xFF3 (2516 B) */
    Tsi148_CSR_t csr;                   /* 0xFF4..0xFFF */
} Tsi148_CRG_t; /* sizeof == 0x1000 */
/* Funkcja testuj¹ca – implementacja w .c */
void tsi148_check_offsets(void);

extern volatile Tsi148_CRG_t* base;

#endif /* TSI148_REGS_H */
