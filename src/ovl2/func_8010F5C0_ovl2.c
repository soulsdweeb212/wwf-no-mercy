#include "common.h"

typedef struct {
    u8 pad0[0x254];
    f32 unk254;
    f32 unk258;
    f32 unk25C;
    s32 unk260;
    u8 pad264[0xB4];
} Obj;

typedef struct {
    s16 x;
    s16 z;
    u16 rot;
    u16 unk6;
} Spot;

extern Obj *D_80106128;
extern s32 D_80106688[];
extern Spot D_8012E060[];

void func_8010F5C0_ovl2(s32 arg0, s32 arg1) {
    Obj *p = &D_80106128[arg0];

    p->unk254 = D_8012E060[D_80106688[arg0]].x;
    p->unk25C = D_8012E060[D_80106688[arg0]].z;
    p->unk260 = D_8012E060[D_80106688[arg0]].rot;
    if (arg1 != -4 && arg1 != -3 && p->unk254 > -300.0f && p->unk254 < 300.0f && p->unk25C > -300.0f && p->unk25C < 300.0f) {
        p->unk258 = 90.0f;
    } else {
        p->unk258 = 0.0f;
    }
}
