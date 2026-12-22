#include "common.h"

typedef struct {
    u8 pad0[6];
    u16 unk6;
    u8 pad8[2];
    u8 unkA;
    u8 padB;
    u8 unkC;
    u8 unkD;
    u8 unkE;
} S54;

typedef struct {
    u16 unk0[4];
    u8 unk8;
    u8 unk9;
} E58;

typedef struct {
    u8 pad0[0x10];
    u8 unk10;
    u8 unk11;
    u8 pad12[0x1E];
    u16 unk30;
    u16 unk32;
    u8 pad34[0x20];
#ifdef TARGET_PC
    /* PC: N64 +0x54, the current match's address; the PC keeps its row number in D_800F8FA4 */
    s32 matchRow;
#else
    S54 *unk54;
#endif
    E58 unk58[10];
} S80097EC0;
#ifdef TARGET_PC
/* PC: this view of the run record keeps the offsets of port_decls.h's RunRecord, and E58 those of its rows,
 * RunMatchLog (unk8 the match's kind, unk9 its result). */
_Static_assert(offsetof(S80097EC0, matchRow) == offsetof(RunRecord, matchRow) &&
                   offsetof(S80097EC0, unk58) == offsetof(RunRecord, unk58),
               "S80097EC0 follows RunRecord");
_Static_assert(sizeof(E58) == sizeof(RunMatchLog) && offsetof(E58, unk8) == offsetof(RunMatchLog, kind) &&
                   offsetof(E58, unk9) == offsetof(RunMatchLog, result),
               "E58 follows RunMatchLog");
#endif

typedef struct {
    u8 pad0[0x104];
    s32 unk104;
} S800A9478;

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 pad2[10];
} E800FBE72;

void func_80135728_ovl3(s32);
void func_800E2BC0_ovl1(s32);
void func_800EC554_ovl1(s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EE3C4_ovl1 */
u8 func_800EE3C4_ovl1(u8, s32);
#endif
s32 func_800EE3EC_ovl1(s32);
#ifdef TARGET_PC
/* PC: func_800EE4FC_ovl1 returns a u16, as its definition does. */
u16 func_800EE4FC_ovl1(s32);
#else
s32 func_800EE4FC_ovl1(s32);
#endif
extern s32 D_800457AC;
extern S80097EC0 D_80097EC0;
extern u8 D_8009ED20[];
#ifdef TARGET_PC
/* PC: D_800A10F1 is the byte at +0xD of D_800A10E4 and D_800A6028 the four s32 at +0x70 of D_800A5FB8, the only
 * variables there (docs/port.md, "Names inside other objects"). */
extern u8 D_800A10E4[];
extern s32 D_800A5FB8[];
#define D_800A10F1 D_800A10E4[0xD]
#define D_800A6028 (&D_800A5FB8[0x70 / 4])
extern s32 D_800A4038[];
#else
extern u8 D_800A10F1;
extern s32 D_800A4038[];
extern s32 D_800A6028[];
#endif
extern s32 D_800A8958[];
extern S800A9478 D_800A9478;
#ifdef TARGET_PC
/* PC: D_800AA070 is the s32s at +0x20 and D_800AA084 the s32 at +0x34 of overlay 4's D_800AA050, the only variable
 * there (docs/port.md, "Names inside other objects"). */
extern s32 D_800AA050[];
#define D_800AA070 (&D_800AA050[0x20 / 4])
#define D_800AA084 D_800AA050[0x34 / 4]
#else
extern s32 D_800AA070[];
extern s32 D_800AA084;
#endif
extern u16 D_800BD4D0[];
extern u8 D_800BD5A0;
extern u8 D_800BD5A2[];
extern u8 D_800F8D98[];
#ifndef TARGET_PC /* on PC, the file reads D_800FBE72 as the field +0xA of the rows of D_800FBE68 (port_decls.h) */
extern E800FBE72 D_800FBE72[];
#endif
extern u16 D_801064C4;

/* func_800EE640_ovl1 - name: setupRunMatch()
 *
 * Sets up the current match of the run from its record (D_80097EC0 + 0x54): the rule flags D_800A9478 + 0x104 by its
 * kind (+0xD), the entrants (pickEntrant, or func_800EE3EC_ovl1 for 5 or more), the lists D_800BD4D0 and D_800BD5A2,
 * the champion slot D_800AA084, the place D_800BD5A0 and D_800A10F1 (func_800EE3C4_ovl1), D_801064C4, the ring
 * (func_800E2BC0_ovl1) and overlay 3's func_80135728_ovl3(0).
 */
void func_800EE640_ovl1(void) {

    E58 *p = &D_80097EC0.unk58[D_80097EC0.unk10 - 1];
    s32 tag = 0;
    s32 flags = 0;
    s32 i;
    s32 j;
    s32 n;

    p->unk0[0] = p->unk0[1] = p->unk0[2] = p->unk0[3] = 0;
#ifdef TARGET_PC
    /* PC: +0x54 holds the current match's row number in D_800F8FA4, not its address (port_decls.h, RunRecord). */
    switch (D_800F8FA4[D_80097EC0.matchRow].unkD) {
#else
    switch (D_80097EC0.unk54->unkD) {
#endif
    case 4:
        flags |= 0x10;
        break;
    case 5:
    case 6:
    case 7:
    case 8:
        flags |= 0x40;
        break;
    case 10:
    case 11:
    case 12:
        flags |= 0x80;
        break;
    case 17:
        flags |= 0x100;
        break;
    case 14:
    case 15:
    case 18:
    case 19:
        tag = -1;
        break;
    }
#ifdef TARGET_PC
    /* PC: the current match's row, as above. */
    switch (D_800F8FA4[D_80097EC0.matchRow].unkD) {
#else
    switch (D_80097EC0.unk54->unkD) {
#endif
    case 0:
    case 5:
    case 10:
    case 14:
    case 15:
    case 17:
        flags |= 1;
        break;
    case 1:
    case 6:
        flags |= 2;
        break;
    case 2:
    case 7:
    case 11:
        flags |= 4;
        break;
    case 3:
    case 8:
    case 12:
    case 16:
    case 18:
    case 19:
        flags |= 8;
        break;
    case 9:
    case 13:
        flags |= 0x200;
        break;
    }
    D_800A9478.unk104 = flags;
#ifdef TARGET_PC
    /* PC: the current match's row, as above. */
    n = D_800F8D98[D_800F8FA4[D_80097EC0.matchRow].unkD];
    p->unk8 = D_800F8FA4[D_80097EC0.matchRow].unkD;
#else
    n = D_800F8D98[D_80097EC0.unk54->unkD];
    p->unk8 = D_80097EC0.unk54->unkD;
#endif
    D_800A4038[0] = D_800A4038[1] = D_800A4038[2] = D_800A4038[3] = -1;
    D_8009ED20[4] = D_8009ED20[5] = D_8009ED20[6] = D_8009ED20[7] = 0;
    for (i = 0; i < 0x65; i++) {
        D_800BD4D0[i] = 0xFFFF;
    }
    if (n >= 5) {
#ifdef TARGET_PC
        /* PC: the current match's row, as above. */
        n = func_800EE3EC_ovl1(D_800F8FA4[D_80097EC0.matchRow].unk6);
    } else {
        i = D_800F8FA4[D_80097EC0.matchRow].unk6;
#else
        n = func_800EE3EC_ovl1(D_80097EC0.unk54->unk6);
    } else {
        i = D_80097EC0.unk54->unk6;
#endif
        for (j = 0; j < n; j++, i++) {
            func_800EC554_ovl1(i, j);
            if ((tag != 0) & (j >= 2)) {
#ifdef TARGET_PC
                /* PC: the N64 reads the byte at +0xB of row i of D_800FBE68: the low byte of the 16-bit field +0xA. */
                D_800AA070[j] = func_800EE4FC_ovl1(D_800FBE68[i].unkA & 0xFF);
#else
                D_800AA070[j] = func_800EE4FC_ovl1((&D_800FBE72[i])->unk1);
#endif
            }
        }
    }
    D_800457AC = n;
    for (i = 0; i < 4; i++) {
        if (D_800A4038[i] <= 0) {
            D_800A4038[i] = D_800A8958[i] = D_800A6028[i] = -1;
        }
        p->unk0[i] = (D_800A4038[i & 3] & 0xFFF) | (D_800A8958[i & 3] << 12);
    }
    for (i = 0; i < n; i++) {
        if (D_800BD4D0[i] == 0) {
            D_800BD4D0[i] = 0xFFFF;
        }
    }
    for (; i < 0x65; i++) {
        D_800BD4D0[i] = 0xFFFF;
    }
    D_800BD5A2[0] = D_800BD5A2[1] = D_800BD5A2[2] = D_800BD5A2[3] = 0;
#ifdef TARGET_PC
    /* PC: the current match's row, as above. */
    D_800AA084 = (D_800F8FA4[D_80097EC0.matchRow].unkC & 0xF) - 1;
#else
    D_800AA084 = (D_80097EC0.unk54->unkC & 0xF) - 1;
#endif
    if (D_800AA084 >= 0) {
        if (D_80097EC0.unk11 == 7) {
            if (D_800A9478.unk104 & 2) {
                D_800BD5A2[2] = D_800AA084 + 1;
                D_800BD5A2[3] = D_800AA084 + 1;
            } else {
                D_800BD5A2[1] = D_800AA084 + 1;
            }
        } else {
            for (i = 0; i < 4; i++) {
                if (D_800A4038[i] == D_80097EC0.unk30 || (D_80097EC0.unk11 == 1 && D_800A4038[i] == D_80097EC0.unk32)) {
                    D_800BD5A2[i] = D_800AA084 + 1;
                }
            }
        }
    }
#ifdef TARGET_PC
    /* PC: the current match's row, as above. */
    D_800BD5A0 = D_800F8FA4[D_80097EC0.matchRow].unkA & 0xF;
    D_800A10F1 = func_800EE3C4_ovl1(D_800BD5A0, (D_800F8FA4[D_80097EC0.matchRow].unkA >> 4) & 7);
    if (D_800F8FA4[D_80097EC0.matchRow].unkA & 0x80) {
#else
    D_800BD5A0 = D_80097EC0.unk54->unkA & 0xF;
    D_800A10F1 = func_800EE3C4_ovl1(D_800BD5A0, (D_80097EC0.unk54->unkA >> 4) & 7);
    if (D_80097EC0.unk54->unkA & 0x80) {
#endif
        D_801064C4 = 1;
    } else {
        D_801064C4 = 0;
    }
    if (tag != 0) {
        D_801064C4 |= 2;
    }
#ifdef TARGET_PC
    /* PC: the current match's row, as above. */
    func_800E2BC0_ovl1(D_800F8FA4[D_80097EC0.matchRow].unkE);
#else
    func_800E2BC0_ovl1(D_80097EC0.unk54->unkE);
#endif
    func_80135728_ovl3(0);
}
