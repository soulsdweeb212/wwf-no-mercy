#include "common.h"

extern f64 D_801501B8;
extern void *D_80159618;
extern void *D_8015A6F0;
extern void *D_8016B8E8;
s32 func_8012E0DC(s32);
s32 func_8012E294(s32, s32);
void func_800FCEB4(s32);
#define F(p, t, o) (*(t *)((char *)(p) + (o)))
void func_80105AD0(void) {
    switch (F(D_8015A6F0, s32, 4)) {
    case 0:
        if (F(D_8015A6F0, s32, 0x24) == 1) {
            if (func_8012E0DC(func_8012E294(F(D_8016B8E8, s32, 0x10C), F(D_80159618, s32, 0x10C))) > 0x400) {
                void *t = SLOT_PTR(void, F(D_8015A6F0, SLOT_OF(void), 0x8C));
                if (F(D_8015A6F0, f32, 0x60) < (f32)(F(t, f32, 0x50) + F(t, s16, 0x54) * D_801501B8)) {
                    F(D_8015A6F0, s16, 0xC) = 0x4000;
                    F(D_8015A6F0, s32, 4)++;
                }
            }
            if ((u32)(F(D_8015A6F0, s32, 0x48) - 2) < 2) return;
        }
        func_800FCEB4(0);
        break;
    case 1:
        if (F(D_8015A6F0, s32, 0x24) != 8) func_800FCEB4(0);
        break;
    }
}
