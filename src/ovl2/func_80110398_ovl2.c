#include "common.h"

typedef struct {
    u8 pad0[0x254];
    f32 unk254;
    f32 unk258;
    f32 unk25C;
    s32 unk260;
    s16 unk264;
    s16 unk266;
    s16 unk268;
    u16 unk26A;
    s16 unk26C;
    u16 unk26E;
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

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80024F84 */
void func_80024F84(s16, s16, s32, s32);
#endif
void func_80025C98(s16, s16, s32);
extern s8 D_800F6330[];
extern Obj *D_80106128;

void func_80110398_ovl2(s32 arg0) {
    Obj *p = &D_80106128[arg0];
    s16 f = -1;
    s32 v = -1;

    switch (p->unk26E & 0xF0) {
    case 0x10:
        f = 0;
        break;
    case 0x30:
        v = 0x1D;
        break;
    case 0x50:
        v = 0xB;
        break;
    case 0x70:
        v = 0x16;
        break;
    case 0x20:
        v = 0x1B;
        break;
    case 0x40:
        v = 0x19;
        break;
    case 0x60:
        v = 3;
        break;
    case 0x80:
        v = 7;
        break;
    default:
        if (p->unk26A & 4) {
            v = D_800F6330[p->unk2E8];
        }
        break;
    }
    func_80025C98(arg0, arg0, -(f < 0));
    func_80024F84(arg0, arg0, v, 0);
}
