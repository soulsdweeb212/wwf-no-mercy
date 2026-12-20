#include "common.h"

typedef struct {
    u8 pad0[0xC];
    u8 unkC;
    u8 padD[2];
    u8 unkF;
} Unk54;

typedef struct {
    u8 pad0[0x13];
    u8 unk13;
    u8 pad14[4];
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    u16 unk24;
    u8 pad26[2];
    u16 unk28;
    u8 pad2A[0x2A];
#ifdef TARGET_PC
    /* PC: N64 +0x54, the current match's address; the PC keeps its row number in D_800F8FA4 */
    s32 matchRow;
#else
    Unk54 *unk54;
#endif
} Unk80097EC0;
#ifdef TARGET_PC
/* PC: this view of the run record keeps the offsets of port_decls.h's RunRecord. */
_Static_assert(offsetof(Unk80097EC0, matchRow) == offsetof(RunRecord, matchRow), "Unk80097EC0 follows RunRecord");
#endif

typedef struct {
    u8 unk0;
    u8 unk1;
    u16 unk2;
    u16 unk4;
    u16 unk6;
} Unk800EE1F0;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800D9A10_ovl1 (it takes a u32) */
void func_800D9A10_ovl1(u8);
#endif
void func_800E2C44_ovl1(void);
void func_800EBC40_ovl1(s32, s32, s32, s32);
void func_800EDFBC_ovl1(void);
Unk800EE1F0 *func_800EE1F0_ovl1(void);
extern Unk80097EC0 D_80097EC0;
extern u8 D_800F8DAC[];
extern s32 D_80104C20;
extern s16 D_801066D8;

/* func_800EECE0_ovl1 - name: afterRunMatch()
 *
 * After a match of the run: picks opponents again if the match has them, opens a row the result gives (+1 of
 * func_800EE1F0_ovl1's record), and when the record has a score (+4) starts counting it (state 7); else returns 6 to
 * play again or 10 when the tries are used up.
 */
s32 func_800EECE0_ovl1(void) {
    Unk800EE1F0 *p = func_800EE1F0_ovl1();
    s32 ret;
    u16 t;

#ifdef TARGET_PC
    /* PC: +0x54 holds the current match's row number in D_800F8FA4, not its address (port_decls.h, RunRecord). */
    if (D_800F8FA4[D_80097EC0.matchRow].unkC != 0) {
#else
    if (D_80097EC0.unk54->unkC != 0) {
#endif
        func_800EDFBC_ovl1();
    }
    if (p->unk1 != 0) {
        func_800D9A10_ovl1(D_800F8DAC[p->unk1]);
        func_800E2C44_ovl1();
    }
    if (p->unk4 != 0) {
        func_800EBC40_ovl1(-1, -1, 1, -1);
        D_80097EC0.unk24 = p->unk4;
        t = p->unk6;
        D_80104C20 = 0;
        D_80097EC0.unk20 = D_80097EC0.unk18;
        D_80097EC0.unk28 = t;
#ifdef TARGET_PC
        /* PC: the current match's row, as above. */
        D_80097EC0.unk1C = p->unk2 * (10 - D_80097EC0.unk13 * (D_800F8FA4[D_80097EC0.matchRow].unkF >> 4)) / 10;
        ret = 7;
    } else if (D_80097EC0.unk13 < (D_800F8FA4[D_80097EC0.matchRow].unkF & 0xF)) {
#else
        D_80097EC0.unk1C = p->unk2 * (10 - D_80097EC0.unk13 * (D_80097EC0.unk54->unkF >> 4)) / 10;
        ret = 7;
    } else if (D_80097EC0.unk13 < (D_80097EC0.unk54->unkF & 0xF)) {
#endif
        D_801066D8 = 0;
        ret = 6;
    } else {
        ret = 10;
    }
    return ret;
}
