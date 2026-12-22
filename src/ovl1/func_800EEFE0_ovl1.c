#include "common.h"

typedef struct {
    u8 pad0[2];
    u16 unk2;
} S54;

typedef struct {
    u8 pad0[0x13];
    u8 unk13;
    u16 unk14;
    u16 unk16;
    u8 pad18[0x10];
    u16 unk28;
    u8 pad2A[0x2A];
#ifdef TARGET_PC
    /* PC: N64 +0x54, the current match's address; the PC keeps its row number in D_800F8FA4 */
    s32 matchRow;
#else
    S54 *unk54;
#endif
} S80097EC0;
#ifdef TARGET_PC
/* PC: this view of the run record keeps the offsets of port_decls.h's RunRecord. */
_Static_assert(offsetof(S80097EC0, matchRow) == offsetof(RunRecord, matchRow), "S80097EC0 follows RunRecord");
#endif

#ifdef TARGET_PC
/* PC: arg0 and D_80159F68's +0x14 point to overlay 3's menu entries (MenuEntry); the N64's +0xD2 of the first is +0x4A
 * of the second entry (0x88 bytes each on the N64). */
typedef MenuEntry S80159F7C;
#else
typedef struct {
    u8 pad0[0xD2];
    u16 unkD2;
} S80159F7C;
#endif

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800173C0 */
void func_800173C0(s32);
#endif
void func_800EBB68_ovl1(s32);
void func_800ECFFC_ovl1(s32);
void func_800ED628_ovl1(s32);
s32 func_800EEE28_ovl1(void);
extern S80097EC0 D_80097EC0;
extern s32 D_800A872C;
extern s32 D_800A93C4;
extern s16 D_801066D8;
#ifdef TARGET_PC
/* PC: D_80159F6C is +4 of overlay 3's menu screen 23 at D_80159F68, whose +0x14 holds an address (at +0x18 on the PC).
 * This function runs only beside overlay 3, so the PC reaches both through D_80158360_ovl3[23] (MenuScreen; pc_rules
 * 3.8 and 3.9). */
#define D_80159F68 (D_80158360_ovl3[23])
#else
extern struct {
    s16 unk0;
    u8 pad2[0xE];
    S80159F7C *unk10;
} D_80159F6C;
#endif

/* func_800EEFE0_ovl1 - name: runMatchResult(winner)
 *
 * Handles the result of a match of the run by D_80097EC0 + 0x16, where winner is compared with D_80159F6C + 0x10
 * (k = 0 when they are the same): marks the record (+0xD2 bit 0), sets up the next match (setupMatchEntrants), saves
 * (func_800ECFFC_ovl1), or goes back (D_800A872C = 0x2A). Returns 0x17 or the next state.
 */
s32 func_800EEFE0_ovl1(S80159F7C *arg0) {
    s32 pad[50];
    s32 r = 0x17;
#ifdef TARGET_PC
    /* PC: D_80159F6C + 0x10 is D_80159F68's +0x14, as above. */
    s32 k = arg0 == D_80159F68.unk14 ? 0 : -1;
#else
    s32 k = arg0 == D_80159F6C.unk10 ? 0 : -1;
#endif

    switch (D_80097EC0.unk16) {
    case 0:
        if (k == 0) {
            func_800EBB68_ovl1(2);
#ifdef TARGET_PC
            /* PC: D_80159F68's +0x14, as above: the N64's +0xD2 is entry 1's +0x4A. */
            D_80159F68.unk14[1].unk4A |= 1;
#else
            D_80159F6C.unk10->unkD2 |= 1;
#endif
        } else {
            D_801066D8 = 1;
            func_800EBB68_ovl1(1);
        }
        break;
    case 1:
        if (D_801066D8 == 0) {
            r = 0x16;
        } else {
            func_800EBB68_ovl1(0);
        }
        break;
    case 2:
        if (k == 0) {
            D_80097EC0.unk16 = 3;
            D_80097EC0.unk13 = 0;
#ifdef TARGET_PC
            /* PC: +0x54 holds the current match's row number in D_800F8FA4, not its address */
            D_80097EC0.unk28 = D_800F8FA4[D_80097EC0.matchRow].unk2;
#else
            D_80097EC0.unk28 = D_80097EC0.unk54->unk2;
#endif
            func_800ED628_ovl1(D_80097EC0.unk28);
        } else {
            func_800173C0(0x413);
            func_800ECFFC_ovl1(0);
#ifdef TARGET_PC
            /* PC: D_80159F68's +0x14 (entry 1's +0x4A) and +4, as above. */
            D_80159F68.unk14[1].unk4A |= 1;
            D_80159F68.unk4 = 0;
#else
            D_80159F6C.unk10->unkD2 |= 1;
            D_80159F6C.unk0 = 0;
#endif
        }
        break;
    case 6:
        if (D_801066D8 == 0) {
            D_80097EC0.unk13++;
            D_80097EC0.unk16 = 4;
            r = func_800EEE28_ovl1();
        } else {
            D_800A872C = 0x2A;
            D_800A93C4 = 0;
        }
        break;
    case 10:
        D_800A872C = 0x2A;
        D_800A93C4 = 0;
        break;
    case 8:
        if (D_80097EC0.unk28 == 0) {
            D_80097EC0.unk16 = 9;
            r = func_800EEE28_ovl1();
        } else {
            func_800ED628_ovl1(D_80097EC0.unk28);
        }
        break;
    }
    return r;
}
