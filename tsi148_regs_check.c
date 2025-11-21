#include <stdio.h>
#include <stddef.h>
#include "tsi148_regs.h"

/* Kompilacyjne asercje offsetów i rozmiarów */
#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
#define STATIC_ASSERT(cond, msg) _Static_assert(cond, msg)
#else
#define STATIC_ASSERT(cond, msg) typedef char static_assertion_##msg[(cond) ? 1 : -1]
#endif

// dzia³a równie¿ dla zagnie¿d¿onych pól, np. pcfs.DEVI_VENI
#define CHECK_OFFSET(type, field, off) \
    STATIC_ASSERT(((size_t)&(((type *)0)->field)) == (off), bad_offset_##type##_##field)

// dla rozmiaru struktur
#define CHECK_SIZE(type, sz) \
    STATIC_ASSERT(sizeof(type) == (sz), bad_sizeof_##type)

void tsi148_check_offsets(void) {
	/* ===== PCFS ===== */

	CHECK_OFFSET(Tsi148_PCFS_t, DEVI_VENI, 0x000);
	uint32_t a = offsetof(Tsi148_PCFS_t,PCIXSTAT);
	printf("0x%X\n", a);
	CHECK_OFFSET(Tsi148_PCFS_t, STAT_CMMD, 0x004);
	CHECK_OFFSET(Tsi148_PCFS_t, CLAS_REVI, 0x008);
	CHECK_OFFSET(Tsi148_PCFS_t, HEAD_MLAT_CLSZ, 0x00C);
	CHECK_OFFSET(Tsi148_PCFS_t, MBARL, 0x010);
	CHECK_OFFSET(Tsi148_PCFS_t, MBARU, 0x014);
	/* 0x018..0x028 reserved (5 dwordów) */
	CHECK_OFFSET(Tsi148_PCFS_t, SUBI_SUBV, 0x02C);
	/* 0x030 reserved */
	CHECK_OFFSET(Tsi148_PCFS_t, CAPP, 0x034);
	/* 0x038 reserved */
	CHECK_OFFSET(Tsi148_PCFS_t, MXLA_MNGN_INTP_INTL, 0x03C);
	CHECK_OFFSET(Tsi148_PCFS_t, PCIXCAP, 0x040);
	CHECK_OFFSET(Tsi148_PCFS_t, PCIXSTAT, 0x044);
	/* 0x048..0x0FC reserved */
	CHECK_SIZE(Tsi148_PCFS_t, 0x100); /* 256 B */

	/* ===== LCSR (offsety lokalne od pocz¹tku LCSR) ===== */
	/* Outbound Translation 0: CRG 0x100..0x11C => local 0x000..0x01C */

	/* Sprawdzenie pierwszego rejestru (OTSAU) w pierwszym oknie (OT[0]) */
	//    CHECK_OFFSET(Tsi148_LCSR_t, OT[0].OTSAU, 0x00);
	//    CHECK_OFFSET(Tsi148_LCSR_t, OT[0].OTAT, 0x1C);
	//    CHECK_OFFSET(Tsi148_LCSR_t, OT[7].OTSAU, 0xE0);
	//    CHECK_OFFSET(Tsi148_LCSR_t, OT[7].OTAT, 0xFC);

	/* Rezerwa i VIACK: CRG 0x200..0x21C => local 0x100..0x11C */
	CHECK_OFFSET(Tsi148_LCSR_t, Reserved_0x200, 0x100); /* CRG+0x200 (reserved) */
	CHECK_OFFSET(Tsi148_LCSR_t, VIACK_regs, 0x104); /* VIACK1..7: CRG+0x204..0x21C *//*  */

	/* RMW block: CRG 0x220..0x230 => local 0x120..0x130 */
	CHECK_OFFSET(Tsi148_LCSR_t, RMWAU, 0x120);
	CHECK_OFFSET(Tsi148_LCSR_t, RMWAL, 0x124);
	CHECK_OFFSET(Tsi148_LCSR_t, RMWEN, 0x128);
	CHECK_OFFSET(Tsi148_LCSR_t, RMWC, 0x12C);
	CHECK_OFFSET(Tsi148_LCSR_t, RMWS, 0x130); /* :contentReference[oaicite:2]{index=2} */

	/* VME/PCI ctrl: CRG 0x234..0x240 => local 0x134..0x140 */
	CHECK_OFFSET(Tsi148_LCSR_t, VMCTRL, 0x134);
	CHECK_OFFSET(Tsi148_LCSR_t, VCTRL, 0x138);
	CHECK_OFFSET(Tsi148_LCSR_t, VSTAT, 0x13C);
	CHECK_OFFSET(Tsi148_LCSR_t, PCSR, 0x140);

	/* VME Fault Log */
	CHECK_OFFSET(Tsi148_LCSR_t, VMEFL, 0x150);

	/* Exception: CRG 0x260..0x268 => local 0x160..0x168 */
	CHECK_OFFSET(Tsi148_LCSR_t, VEAU, 0x160);
	CHECK_OFFSET(Tsi148_LCSR_t, VEAL, 0x164);
	CHECK_OFFSET(Tsi148_LCSR_t, VEAT, 0x168);
	/* Inbound windows: CRG 0x300..0x3FF => local 0x200..0x2FF */
	/* POPRAWKA: U¿ywamy nazwy 'IT' (z pliku .h), a nie 'Inbound_Windows' */
	//    CHECK_OFFSET(Tsi148_LCSR_t, IT[0].ITSAU, 0x200);
	//    CHECK_OFFSET(Tsi148_LCSR_t, IT[0].Reserved_IT, 0x21C);
	//    CHECK_OFFSET(Tsi148_LCSR_t, IT[7].ITSAU, 0x2E0);
	//    CHECK_OFFSET(Tsi148_LCSR_t, IT[7].Reserved_IT, 0x2FC);

	/* Base/offset/attr: CRG 0x400..0x42C => local 0x300..0x32C */
	CHECK_OFFSET(Tsi148_LCSR_t, GBAU, 0x300);
	CHECK_OFFSET(Tsi148_LCSR_t, GBAL, 0x304);
	CHECK_OFFSET(Tsi148_LCSR_t, GCSRAT, 0x308);
	CHECK_OFFSET(Tsi148_LCSR_t, CBAU, 0x30C);
	CHECK_OFFSET(Tsi148_LCSR_t, CBAL, 0x310);
	CHECK_OFFSET(Tsi148_LCSR_t, CRGAT, 0x314);
	CHECK_OFFSET(Tsi148_LCSR_t, CROU, 0x318);
	CHECK_OFFSET(Tsi148_LCSR_t, CROL, 0x31C);
	CHECK_OFFSET(Tsi148_LCSR_t, CRAT, 0x320);
	CHECK_OFFSET(Tsi148_LCSR_t, LMBAU, 0x324);
	CHECK_OFFSET(Tsi148_LCSR_t, LMBAL, 0x328);
	CHECK_OFFSET(Tsi148_LCSR_t, LMAT, 0x32C); /* :contentReference[oaicite:4]{index=4} */

	/* Timery/przerwania: CRG 0x430..0x45C => local 0x330..0x35C */
	CHECK_OFFSET(Tsi148_LCSR_t, BCU64, 0x330);
	CHECK_OFFSET(Tsi148_LCSR_t, BCL64, 0x334);
	CHECK_OFFSET(Tsi148_LCSR_t, BPGTR, 0x338);
	CHECK_OFFSET(Tsi148_LCSR_t, BPCTR, 0x33C);
	CHECK_OFFSET(Tsi148_LCSR_t, VICR, 0x340);
	CHECK_OFFSET(Tsi148_LCSR_t, INTEN, 0x348);
	CHECK_OFFSET(Tsi148_LCSR_t, INTEO, 0x34C);
	CHECK_OFFSET(Tsi148_LCSR_t, INTS, 0x350);
	CHECK_OFFSET(Tsi148_LCSR_t, INTC, 0x354);
	CHECK_OFFSET(Tsi148_LCSR_t, INTM1, 0x358);
	CHECK_OFFSET(Tsi148_LCSR_t, INTM2, 0x35C); /* :contentReference[oaicite:5]{index=5} */

	/* DMA 0/1 */
	CHECK_OFFSET(Tsi148_LCSR_t, DCTL0, 0x400);
	CHECK_OFFSET(Tsi148_LCSR_t, DDBS0, 0x444);
	CHECK_OFFSET(Tsi148_LCSR_t, DCTL1, 0x480);
	CHECK_OFFSET(Tsi148_LCSR_t, DDBS1, 0x4C4); /* :contentReference[oaicite:6]{index=6} */

	CHECK_SIZE(Tsi148_LCSR_t, 0x500); /* 1280 B */

	/* ===== GCSR ===== */
	CHECK_OFFSET(Tsi148_GCSR_t, DEVI_VENI, 0x000);
	CHECK_OFFSET(Tsi148_GCSR_t, GCTRL_GA_REVID, 0x004);
	CHECK_OFFSET(Tsi148_GCSR_t, SEMAPHORE0_3, 0x008);
	CHECK_OFFSET(Tsi148_GCSR_t, SEMAPHORE4_7, 0x00C);
	CHECK_OFFSET(Tsi148_GCSR_t, MBOX0, 0x010);
	CHECK_OFFSET(Tsi148_GCSR_t, MBOX3, 0x01C);
	CHECK_SIZE(Tsi148_GCSR_t, 0x20);

	/* ===== CSR ===== */
	CHECK_OFFSET(Tsi148_CSR_t, CSRBCR, 0x000);
	CHECK_OFFSET(Tsi148_CSR_t, CSRBSR, 0x004);
	CHECK_OFFSET(Tsi148_CSR_t, CBAR, 0x008);
	CHECK_SIZE(Tsi148_CSR_t, 0x0C);

	/* ===== Ca³e CRG ===== */

	//    CHECK_OFFSET(Tsi148_CRG_t, pcfs.DEVI_VENI, 0x000);
	//    CHECK_OFFSET(Tsi148_CRG_t, pcfs.PCIXSTAT, 0x044);
	//    CHECK_OFFSET(Tsi148_CRG_t, lcsr.OT[0].OTSAU, 0x100);
	//    CHECK_OFFSET(Tsi148_CRG_t, lcsr.DDBS1, 0x5C4);
	//    CHECK_OFFSET(Tsi148_CRG_t, gcsr.DEVI_VENI, 0x600);
	//    CHECK_OFFSET(Tsi148_CRG_t, gcsr.MBOX3, 0x61C);
	//    CHECK_OFFSET(Tsi148_CRG_t, csr.CSRBCR, 0xFF4);
	//    CHECK_OFFSET(Tsi148_CRG_t, csr.CBAR, 0xFFC);
	uint32_t b = offsetof(Tsi148_CRG_t,gcsr.MBOX3);
	printf("0x%X\n", b);
	CHECK_SIZE(Tsi148_CRG_t, 0x1000);

	puts("Offset check passed.");
}
