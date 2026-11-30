#include "common.h"

typedef struct {
    u8 pad0[0x254];
    f32 unk254[3];
    u8 pad260[0xA8];
    s32 unk308;
    u8 pad30C[0xC];
} Obj;

void func_800E6020_ovl1(s32, f32 *, s32);
extern Obj *D_80106128;

void func_8010F570_ovl2(s32 arg0, s32 arg1) {
    Obj *p = &D_80106128[arg0];

    func_800E6020_ovl1(arg0, p->unk254, arg1 & -(p->unk308 == 4));
}
