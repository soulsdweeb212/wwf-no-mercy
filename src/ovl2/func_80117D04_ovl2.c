#include "common.h"

typedef struct {
    u8 pad0[0x254];
    f32 unk254;
    f32 unk258;
    f32 unk25C;
    s32 unk260;
    u16 unk264;
    s16 unk266;
    s16 unk268;
    u8 pad26A[0x8E];
    s16 unk2F8;
    s16 unk2FA;
    s16 unk2FC;
    u8 pad2FE[0xA];
    s32 unk308;
    s16 unk30C;
} Obj;

typedef struct {
    s32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    s32 unk10;
    s16 unk14;
} Evt;

void func_80110398_ovl2(s32);
void func_80117A3C_ovl2(Obj *, Evt *);

void func_80117D04_ovl2(s32 arg0, Obj *arg1, Evt *arg2, s32 arg3) {
    if (arg3 == 0 && (arg1->unk308 & 0x80)) {
        if (arg1->unk2FC == 0) {
            if (arg1->unk266 == arg1->unk268) {
                arg1->unk308 = 4;
                func_80110398_ovl2(arg0);
                arg1->unk30C = 1;
            } else {
                arg1->unk2F8 = 0;
            }
        } else {
            arg1->unk2F8 = 0;
        }
    }
    if (arg2->unk14 >= 0) {
        func_80117A3C_ovl2(arg1, arg2);
    }
    arg1->unk254 = arg2->unk4;
    arg1->unk258 = arg2->unk8;
    arg1->unk25C = arg2->unkC;
    arg1->unk260 = arg2->unk10;
}
