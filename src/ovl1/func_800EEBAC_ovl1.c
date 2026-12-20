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
