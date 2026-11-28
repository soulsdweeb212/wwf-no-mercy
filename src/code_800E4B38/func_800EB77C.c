#include "common.h"

#define F(p, t, o) (*(t *)((u8 *)(p) + (o)))
extern void func_800EB824(void *a, s32 b, void *c);
extern s32 func_8012C928(void *, f32, s32, s32);
extern s32 func_8012F660(void *, s32);
extern s32 func_8012F848(void *, s32, s32);
extern s32 func_801128C8(void *, s32);
extern s32 func_8012CA7C(void *, void *, s32, s32);
extern s32 func_80130878(void *, s32);
extern void func_800EC990(void *, void *, s32);
extern void func_800EB77C(void *, s32, void *, s32);
extern void func_800EE1E4(void *);

void func_800EB77C(void *arg0, s32 arg1, void *arg2, s32 arg3) {
    func_800EB824(arg0, arg1, arg2);
    F(arg0, u16, 0x80) |= 1;
    F(arg2, u16, 0x80) |= 1;
    F(arg0, u16, 0x88) |= 2;
    F(arg2, u16, 0x88) |= 2;
}

void func_800E9F90(void *arg0) {
    F(F(arg0, void *, 0x2C), u16, 0x80) |= 1;
    switch (F(F(arg0, void *, 0x2C), s32, 0x18)) {
    case 0:
        func_8012F848(F(arg0, void *, 0x2C), 0x2E6F, 3);
        F(F(arg0, void *, 0x2C), s32, 0x18) = F(F(arg0, void *, 0x2C), s32, 0x18) + 1;
        return;
    case 1:
        func_8012C928(F(arg0, void *, 0x2C), 1.0f, 0, 0xFFFFE);
        func_8012F660(arg0, 0);
        return;
    }
}

s32 func_800ED518(u8 *arg0, u8 *arg1) {
    arg1[0xF0] = 0;
    arg0[0xF0] = 0;
    if ((F(F(arg1, void *, 0x310), s32, 0x20) & 1) && (F(F(arg0, void *, 0x2E4), s32, 0x34) & 0x1000) && ((arg0[0xEE] & 4) || !(arg1[0xEE] & 4))) {
        if (func_801128C8(arg0, 8) != 0) {
            arg0[0xF0] = 2;
            return 1;
        }
        return 0;
    }
    return 0;
}

void func_800E95E0(void *arg0) {
    func_8012CA7C(F(arg0, void *, 0x2C), F(arg0, void *, 0x30), 0, 0);
    if (F(F(arg0, u8 *, 0x30), u8, 0xF0) & 1) {
        func_8012F848(F(arg0, void *, 0x2C), func_80130878(F(arg0, void *, 0x2C), 0), 1);
        func_800EC990(F(arg0, void *, 0x2C), F(arg0, void *, 0x30), 1);
        func_800EB77C(F(arg0, void *, 0x2C), 0x5D, F(arg0, void *, 0x30), 0x5E);
    }
    func_800EE1E4(F(arg0, void *, 0x2C));
    func_8012F660(arg0, 0x1A00);
}
