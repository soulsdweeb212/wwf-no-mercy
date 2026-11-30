#include "common.h"

typedef struct {
    u8 pad0[0x264];
    u16 unk264;
    u8 pad266[0x4C];
    u8 unk2B2;
    s8 unk2B3;
    s8 unk2B4;
    s8 unk2B5;
    s8 unk2B6;
    s8 unk2B7;
    s8 unk2B8;
} Obj;

void func_8011E510_ovl2(Obj *);
extern u8 D_80132DD0[];

void func_8011E558_ovl2(Obj *arg0) {
    func_8011E510_ovl2(arg0);
    arg0->unk2B5 = arg0->unk2B8 = 0;
    arg0->unk2B2 = D_80132DD0[arg0->unk264 & 3];
    arg0->unk2B4 = 0;
    arg0->unk2B3 = 0;
}
