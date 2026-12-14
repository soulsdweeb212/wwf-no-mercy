#include "common.h"

s32 func_800173C0(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares these */
s32 func_800EB6D4(void *, s32);
s32 func_8012F848(void *, s32, s32);
s32 func_8012F980(void *, s32, s32);
s32 func_8012FFF0(void *);
s32 func_80131BD0(void *, void *);
#endif
extern s32 D_8014D1E8[];
extern f64 D_8014E9F8;
#define F(p, t, o) (*(t *)((u8 *)(p) + (o)))

void func_800EF4E0(void *arg0) {
    void *a0 = SLOT_PTR(void, F(arg0, SLOT_OF(void), 0x2C));

    switch (F(a0, s32, 0x18)) {
    default:
        return;
    case 0:
        func_8012F848(a0, 0x320B, 9);
        F(SLOT_PTR(void, F(arg0, SLOT_OF(void), 0x2C)), s32, 0x18) += 1;
        return;
    case 1:
        if (F(a0, s16, 0xA2) != 1) return;
        func_800173C0(1);
        F(SLOT_PTR(void, F(arg0, SLOT_OF(void), 0x30)), u16, 0x94) |= 0x1000;
        F(SLOT_PTR(void, F(arg0, SLOT_OF(void), 0x30)), s32, 0) = F(arg0, s32, 0);
#ifdef TARGET_PC
        /* PC: the same text on more lines, because the macros of port.h make it long. */
        F(SLOT_PTR(void, F(arg0, SLOT_OF(void), 0x2C)), s32, 0x10C) =
            D_8014D1E8[F(SLOT_PTR(void, F(arg0, SLOT_OF(void), 0x2C)), s32, 0x60)];
#else
        F(F(arg0, void *, 0x2C), s32, 0x10C) = D_8014D1E8[F(F(arg0, void *, 0x2C), s32, 0x60)];
#endif
        F(SLOT_PTR(void, F(arg0, SLOT_OF(void), 0x2C)), s32, 0x288) = 0;
        F(SLOT_PTR(void, F(arg0, SLOT_OF(void), 0x2C)), f32, 0x28C) = -2.61f;
        F(SLOT_PTR(void, F(arg0, SLOT_OF(void), 0x2C)), s32, 0x290) = 0;
        a0 = SLOT_PTR(void, F(arg0, SLOT_OF(void), 0x2C));
        func_8012F848(a0, 0x320F, 9);
        F(SLOT_PTR(void, F(arg0, SLOT_OF(void), 0x2C)), s32, 0x18) += 1;
        return;
    case 2:
        if (F(a0, s16, 0xA2) == 1) {
            func_8012F980(a0, 0x320F, 8);
            return;
        }
        func_80131BD0(a0, (u8 *)a0 + 0x288);
        a0 = SLOT_PTR(void, F(arg0, SLOT_OF(void), 0x2C));
        if (!((f64)F(a0, f32, 0x100) < D_8014E9F8)) return;
        func_8012F848(a0, 0x3206, 0xE);
        F(SLOT_PTR(void, F(arg0, SLOT_OF(void), 0x2C)), s32, 0x18) += 1;
        return;
    case 3:
        if (F(a0, s16, 0xA2) > 0) return;
        func_8012FFF0(a0);
        F(SLOT_PTR(void, F(arg0, SLOT_OF(void), 0x2C)), s16, 0x82) = 4;
        F(SLOT_PTR(void, F(arg0, SLOT_OF(void), 0x2C)), f32, 0x100) = 0.0f;
        func_800EB6D4(SLOT_PTR(void, F(arg0, SLOT_OF(void), 0x2C)), 0x30);
        return;
    }
}
