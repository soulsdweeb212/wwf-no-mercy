#include "common.h"

typedef struct {
    u8 pad0[0x11];
    u8 unk11;
    u8 pad12[2];
    s16 unk14;
    s16 unk16;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    u8 pad24[0x98];
    u8 unkBC[10];
} Unk80097EC0;

void func_800E451C_ovl1(void);
void func_800E4540_ovl1(void);
s32 func_800ECC70_ovl1(s32, u32);
void func_800ECCC4_ovl1(s32);
void func_800ECFFC_ovl1(s32);
void func_800ED210_ovl1(void);
#ifdef TARGET_PC
/* PC: D_80090B94 is the s32 at +4 of D_80090B90, whose whole 0x10F4 bytes overlay 4 uses (docs/port.md, "Names inside
 * other objects"); func_800E451C_ovl1 and func_800E4540_ovl1 reach it the same way. */
extern u8 D_80090B90[];
#define D_80090B94 (*(s32 *)(D_80090B90 + 4))
#else
extern s32 D_80090B94;
#endif
extern Unk80097EC0 D_80097EC0;
#ifdef TARGET_PC
/* PC: D_800A9578 is the field +0x100 of the record D_800A9478 (port_decls.h, MatchRules), the only variable there. */
extern MatchRules D_800A9478;
#define D_800A9578 D_800A9478.unk100
#else
extern u8 D_800A9578;
#endif
extern s32 D_80104C20;

/* func_800EEBAC_ovl1 - name: finishRun()
 *
 * Ends a run: for run kinds below 7 openRowAndKeepPick (func_800ED210_ovl1), else D_800A9578 = 0xC and it returns
 * 0x1A instead of 0x17. Saves the score: loads the total D_80090B94 from the save image (func_800E451C_ovl1), makes
 * the last match's points (run record +0x18) the count-up amount +0x1C, capped so that the total stays at most
 * 99999990, puts the old total in +0x18 and +0x20, clears D_80104C20, adds the amount to the total and saves it
 * (func_800E4540_ovl1). Then, for each of the ten rows whose byte at +0xBC is not 0xFF, sets the bit of the match in
 * that row's column (+0xBC >> 4) among the bits at +0xC6 (func_800ECCC4_ovl1), clears the current match's number
 * +0x14, keeps the run's state (func_800ECFFC_ovl1) and sets the step +0x16 to 0xB.
 *
 * Worth knowing:
 *   - That the bits at +0xC6 mark the matches played is inferred.
 */
s32 func_800EEBAC_ovl1(void) {
    s32 ret = 0x17;
    s32 i;

    if (D_80097EC0.unk11 < 7) {
        func_800ED210_ovl1();
    } else {
        D_800A9578 = 0xC;
        ret = 0x1A;
    }
    func_800E451C_ovl1();
    D_80097EC0.unk1C = D_80097EC0.unk18;
    D_80097EC0.unk20 = D_80090B94;
    D_80097EC0.unk18 = D_80090B94;
    if ((u32) (D_80090B94 + D_80097EC0.unk1C) > 99999989) {
        D_80097EC0.unk1C = 99999990 - D_80090B94;
    }
    D_80104C20 = 0;
    D_80090B94 += D_80097EC0.unk1C;
    func_800E4540_ovl1();
    for (i = 0; i < 10; i++) {
        if (D_80097EC0.unkBC[i] != 0xFF) {
            func_800ECCC4_ovl1(func_800ECC70_ovl1(i, D_80097EC0.unkBC[i] >> 4));
        }
    }
    D_80097EC0.unk14 = 0;
    func_800ECFFC_ovl1(1);
    D_80097EC0.unk16 = 0xB;
    return ret;
}
