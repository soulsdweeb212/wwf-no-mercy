#include "common.h"

typedef struct {
    u8 pad0[4];
    u8 unk4[0xA];
    u16 unkE;
} Scene;

typedef struct {
    u8 unk0;
    u8 unk1;
} Pair;

void bzero(void *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80108548_ovl5, func_80136C7C_ovl5 and func_801409D4_ovl5 */
void func_80108548_ovl5(s32, s32);
void func_80136C7C_ovl5(s32, s32);
s32 func_801409D4_ovl5(s32, s32, s32, s32, s32, s32);
#endif
extern u8 D_80147AAC;
extern s32 D_801507FC;
extern u8 D_80150800;
extern u8 D_80150801;

/* The message window: 0 closed, 1 busy, 2 closed by the player, 3 yes, 4 no. */
s32 func_801386E0_ovl5(Scene *arg0) {
    if (D_80147AAC == 0) {
        return 0;
    }
    switch (D_80150800 & 0xF0) {
    case 0x10:
        if (arg0->unkE & 0xC000) {
            func_80108548_ovl5(0x403, 0x80);
            func_80136C7C_ovl5(-1, 0);
            bzero(arg0->unk4, 0x14);
            return 2;
        }
        break;
    case 0x20:
        if ((arg0->unkE & 0x200) && D_80150801 != 0) {
            func_80108548_ovl5(0x401, 0x80);
            D_80150801 = 0;
            func_801409D4_ovl5(0, 0x48, 0x24, 1, 0, 0);
            func_801409D4_ovl5(0, 0x49, 0x24, 0, 0, 0);
        }
        if ((arg0->unkE & 0x100) && D_80150801 == 0) {
            func_80108548_ovl5(0x401, 0x80);
            D_80150801 = 1;
            func_801409D4_ovl5(0, 0x48, 0x24, 0, 0, 0);
            func_801409D4_ovl5(0, 0x49, 0x24, 1, 0, 0);
        }
        if (arg0->unkE & 0x8000) {
            if (D_80150801 == 0) {
                func_80108548_ovl5(0x402, 0x80);
                func_80136C7C_ovl5(-1, 0);
                bzero(arg0->unk4, 0x14);
                return 3;
            }
            func_80108548_ovl5(0x403, 0x80);
            func_80136C7C_ovl5(-1, 0);
            bzero(arg0->unk4, 0x14);
            D_801507FC = 0;
            return 4;
        }
        if (arg0->unkE & 0x4000) {
            func_80108548_ovl5(0x403, 0x80);
            func_80136C7C_ovl5(-1, 0);
            bzero(arg0->unk4, 0x14);
            D_801507FC = 0;
            return 4;
        }
        break;
    case 0x30:
        break;
    }
    return 1;
}
