#include "common.h"

typedef struct {
    u8 pad0[0x252];
    u16 unk252;
    f32 unk254;
    f32 unk258;
    f32 unk25C;
    s32 unk260;
    s16 unk264;
    s16 unk266;
    s16 unk268;
    u16 unk26A;
    s16 unk26C;
    s16 unk26E;
    u8 pad270[0x78];
    s8 unk2E8;
    u8 pad2E9[9];
    s16 unk2F2;
    s16 unk2F4;
    s16 unk2F6;
    s16 unk2F8;
    s16 unk2FA;
    s16 unk2FC;
    s16 unk2FE;
    s16 unk300;
    u8 pad302[6];
    s32 unk308;
    s16 unk30C;
    u8 pad30E[0xA];
} Obj;

s32 func_800E1DA8_ovl1(s32, s32);
s32 func_8010EF7C_ovl2(s32, s32);
s32 func_8010EFA0_ovl2(s32, s32);
void func_8010F570_ovl2(s32, s32);
extern s32 D_801056A8[];
extern s32 D_80106450[];
#ifdef TARGET_PC
/* PC: the N64 code reaches D_80106464 by its own address; the C names it D_80106450[5] (see below). */
extern s32 D_80106464;
#endif
extern s32 D_80106620[];

void func_8010F794_ovl2(s32 arg0, Obj *o) {
    o->unk300 = 2;
    switch (D_80106620[arg0]) {
    case 1:
    case 5:
        D_80106620[arg0] += 3;
        break;
    case 9:
        if (o->unk2FE == 0x2F57) {
            o->unk300 = 0;
            if (o->unk2F6 > o->unk2FA) {
                o->unk2FE = 0x2F58;
                D_80106620[arg0]++;
            }
        } else {
            o->unk2FE = 0x2F57;
        }
        break;
    case 10:
        if (o->unk2FE == 0x2DE1 && o->unk2F6 >= 10) {
            o->unk2F6 = o->unk2FA;
        }
        if (o->unk2F6 >= o->unk2FA) {
            if (o->unk2FE == 0x2F58) {
                o->unk300 = 0;
                func_8010F570_ovl2(arg0, -1);
                o->unk2FE = 0x2DE1;
            } else {
                if (o->unk2FE == 0xE2) {
                    o->unk2FE = 0x2F5A;
#ifdef TARGET_PC
                /* PC: the N64 loads the address of D_80106464 itself (lui/addiu %hi/%lo(D_80106464)); the C wrote it as
                 * D_80106450[5], which is past the end of the four entries of D_80106450 on the PC. */
                } else if (D_80106464 & 0xF0) {
#else
                } else if (D_80106450[5] & 0xF0) {
#endif
                    D_80106450[arg0] |= 0x800;
                    o->unk2FE = 0xE2;
                } else {
                    o->unk2FE = 0x2F5A;
                }
                D_80106620[arg0]++;
            }
        }
        break;
    case 11:
        if (o->unk2FE != 0x2DE1 && o->unk2F6 >= o->unk2FA) {
            if (o->unk2FE == -8) {
                D_80106450[arg0] |= 0x400;
                o->unk2FE = 0x2F5A;
            } else if (o->unk2FE == 0xE2) {
                if (o->unk252 & 1) {
                    o->unk300 = 0;
                    o->unk2FE = -8;
#ifdef TARGET_PC
                /* PC: D_80106464, as above. */
                } else if ((D_80106464 & 0xF0) == 0x70) {
#else
                } else if ((D_80106450[5] & 0xF0) == 0x70) {
#endif
                    o->unk2FE = 0xE1;
                    D_80106620[arg0] = 0xF;
                    func_8010F570_ovl2(arg0, -1);
                    D_80106450[arg0] = (D_80106450[arg0] & 0xFF00) | 9;
                    D_801056A8[arg0] = 1;
                    o->unk300 = 0;
                    o->unk2F6 = 0;
                } else {
                    o->unk2FE = 0x2F5A;
                    D_80106450[arg0] |= 0x400;
                    func_8010F570_ovl2(arg0, -1);
                }
            } else {
                o->unk300 = 0;
                D_80106620[arg0]++;
                func_8010F570_ovl2(arg0, -1);
                D_80106450[arg0] = (D_80106450[arg0] & 0xFF00) | 9;
                D_801056A8[arg0] = 1;
                o->unk300 = 0;
                o->unk2FE = -9;
                o->unk2F6 = 0;
            }
        }
        break;
    case 12:
        if (D_80106450[arg0] & 0x400) {
            D_80106620[arg0] = 0xF;
        } else {
            o->unk2FE = (arg0 & 1) ? 0x31C1 : 0xE1;
        }
        break;
    case 13:
        if (func_800E1DA8_ovl1(-1, -1) == 0) {
            if (func_8010EF7C_ovl2(D_80106450[arg0], D_801056A8[arg0] + 1) == 7) {
                D_80106620[arg0] = 0xF;
                o->unk2FE = -5;
                o->unk2F6 = 0;
            } else {
                D_80106450[arg0] |= 0x800;
                if (D_80106450[arg0 ^ 1] & 0x800) {
                    o->unk2FE = 0xE2;
                } else {
                    o->unk2FE = -5;
                }
                D_80106620[arg0]++;
            }
        }
        break;
    case 14:
        if (o->unk2FE == -5) {
            if (D_80106450[arg0 ^ 1] & 0x800) {
                o->unk2FE = 0xE2;
            }
        } else if (o->unk2F6 >= o->unk2FA) {
            if (o->unk2FE == 0xE2 && (o->unk252 & 1)) {
                o->unk300 = 0;
                o->unk2FE = -8;
            } else if (func_8010EFA0_ovl2(D_80106450[arg0], D_801056A8[arg0] + 1) & 0x40) {
                D_801056A8[arg0]++;
                D_80106620[arg0] = 0xC;
                o->unk2FE = (arg0 & 1) ? 0x31C1 : 0xE1;
            } else {
                D_80106450[arg0] |= 0x400;
                func_8010F570_ovl2(arg0, -1);
                o->unk300 = 0;
                o->unk2FE = -9;
                o->unk2F6 = 0;
                D_80106620[arg0]++;
            }
        }
        break;
    case 15:
        o->unk2FE = -5;
        break;
    default:
        o->unk2FE = (arg0 & 1) ? 0x31C1 : 0xE1;
        break;
    }
}
