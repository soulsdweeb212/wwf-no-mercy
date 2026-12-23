#include "common.h"

typedef struct {
    s8 unk0;
    u8 unk1;
    s16 count;
    s16 ids[9];
} Team; /* 0x16 bytes */

typedef struct { s32 n; f32 x; f32 y; f32 unkC; f32 unk10; } Arg;

void func_801390A8_ovl5(s32, s32, s32, s32, s32, s32, s16, s16, s32, s32, s32);
#ifdef TARGET_PC
/* PC: func_801409D4_ovl5 with its definition's types (group D's section of port_decls.h declares the same): its two
 * values are pointer-wide integers. port_decls.h declares func_8000AB9C (s32 a; the ids passed fit in an s16). */
s32 func_801409D4_ovl5(s32 layer, s32 n, s32 op, intptr_t value1, intptr_t value2, s32 which);
#else
s32 func_801409D4_ovl5();
s8 func_8000AB9C(s16, s32);
#endif

void func_80122660_ovl5(s32 arg0, s32 arg1, s32 arg2, Team *arg3, u8 arg4, s32 arg5) {
    Arg a;
    s32 obj = 0x15;
    s32 back;
    s32 x;
    s32 y;
    s32 id;
    s32 n;
    s32 dx;

    if (arg4 != 0) {
        obj = 3;
    }
    back = (arg4 != 0) ? 0xC : 0x1E;
    if (arg0 >= arg3[arg2].count) {
        func_801409D4_ovl5(1, back + arg0, 0, 0x80, 0, 0);
        func_801409D4_ovl5(1, obj + arg0, 0, 0x80, 0, 0);
        return;
    }
    x = (arg0 % 3 - 1) * 29 + 0x58;
    y = (arg0 / 3 - 1) * 29 + 0x80;
    if (arg5 & 4) {
        if (func_801409D4_ovl5(1, obj + arg0, 0x16, 0, 0, 0) != 0) {
            func_801409D4_ovl5(1, obj + arg0, 0x12, 5, 0, 0);
        } else {
            func_801409D4_ovl5(1, obj + arg0, 0, 0x80, 0, 0);
        }
        if (func_801409D4_ovl5(1, back + arg0, 0x16, 0, 0, 0) != 0) {
            func_801409D4_ovl5(1, back + arg0, 0x12, 5, 0, 0);
        } else {
            func_801409D4_ovl5(1, back + arg0, 0, 0x80, 0, 0);
        }
    } else {
        id = arg3[arg2].ids[arg0];
        if (id == -1) {
            n = 100;
        } else if (id & 0x8000) {
            n = 101;
        } else {
            n = func_8000AB9C(id, arg1);
            if ((u32)n >= 100) {
                n = 0;
            }
        }
        func_801390A8_ovl5(1, obj + arg0, x, y, 0x1C, 0x1C, n * 2 + 0x4AAE, n * 2 + 0x4AAD, -1, -1, 0x1000);
        func_801409D4_ovl5(1, obj + arg0, 8, 0xFFAFAFAF, 0, 0);
        func_801409D4_ovl5(1, obj + arg0, 0xA, 0xC8, 0, 0);
        func_801390A8_ovl5(1, back + arg0, x, y, 0x1C, 0x1C, 0x4A94, 0x4A93, -1, -1, 0);
        func_801409D4_ovl5(1, back + arg0, 0xA, 0x64, 0, 0);
        if ((id & 0x7FFF) > 0xA00) {
            func_801409D4_ovl5(1, back + arg0, 8, 0xFFFF2060, 0, 0);
        } else {
            func_801409D4_ovl5(1, back + arg0, 8, -1, 0, 0);
        }
        if (arg5 & 2) {
            func_801409D4_ovl5(1, obj + arg0, 0x10, 0xA, 0, 0);
            func_801409D4_ovl5(1, back + arg0, 0x10, 0xA, 0, 0);
        }
        if (arg5 & 1) {
            func_801409D4_ovl5(1, obj + arg0, 0, 0x8005, 0xC8, 0);
            func_801409D4_ovl5(1, back + arg0, 0, 0x8005, 0x64, 0);
        }
    }
    a.n = 5;
    dx = (arg5 & 8) ? 100 : 0;
    if (arg5 & 0x10) {
        dx = -100;
    }
    if (dx != 0) {
        if (arg5 & 4) {
            a.x = (arg0 % 3 - 1) * 29 + 0x58 - dx;
            a.y = (arg0 / 3 - 1) * 29 + 0x80;
#ifdef TARGET_PC
            /* PC: func_801409D4_ovl5 takes its two values as pointer-wide integers (group D's section of
             * port_decls.h), so the addresses pass whole. */
            func_801409D4_ovl5(1, obj + arg0, 0xB, (intptr_t)&a, 0, 0);
            func_801409D4_ovl5(1, back + arg0, 0xB, (intptr_t)&a, 0, 0);
#else
            func_801409D4_ovl5(1, obj + arg0, 0xB, &a, 0, 0);
            func_801409D4_ovl5(1, back + arg0, 0xB, &a, 0, 0);
#endif
        }
        if (arg5 & 2) {
            a.x = (arg0 % 3 - 1) * 29 + 0x58;
            a.y = (arg0 / 3 - 1) * 29 + 0x80;
            func_801409D4_ovl5(1, obj + arg0, 2, (s32)(a.x + dx), (s32)a.y, 0);
            func_801409D4_ovl5(1, back + arg0, 2, (s32)(a.x + dx), (s32)a.y, 0);
#ifdef TARGET_PC
            /* PC: as above. */
            func_801409D4_ovl5(1, obj + arg0, 0xB, (intptr_t)&a, 0, 0);
            func_801409D4_ovl5(1, back + arg0, 0xB, (intptr_t)&a, 0, 0);
#else
            func_801409D4_ovl5(1, obj + arg0, 0xB, &a, 0, 0);
            func_801409D4_ovl5(1, back + arg0, 0xB, &a, 0, 0);
#endif
        }
    }
}
