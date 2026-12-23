#include "common.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    s16 count;
    s16 ids[9];
} Team; /* 0x16 bytes */

void func_801390A8_ovl5(s32, s32, s32, s32, s32, s32, s16, s16, s32, s32, s32);
#ifdef TARGET_PC
/* PC: port_decls.h declares func_8000AB9C (s32 a; the ids passed fit in an s16). func_801409D4_ovl5 with its
 * definition's types (group D's section of port_decls.h declares the same): its two values are pointer-wide
 * integers. */
s32 func_801409D4_ovl5(s32 layer, s32 n, s32 op, intptr_t value1, intptr_t value2, s32 which);
#else
s32 func_801409D4_ovl5(s32, s32, s32, s32, s32, s32);
s8 func_8000AB9C(s16, s32);
#endif
extern u32 D_8016D9D4;
extern u8 D_801504F0;

void func_80122C40_ovl5(s32 arg0, s32 arg1, s32 arg2, Team *arg3, s32 arg4, u8 arg5) {
    s32 obj;
    s32 x;
    s32 y;
    s32 id;
    s32 n;

    if (arg0 == -1) {
        func_801390A8_ovl5(1, 0x34, 0x104, 0x8C, 0x28, 0x14, 0x4A90, 0x4A8F, -1, -1, 0x1001);
        func_801390A8_ovl5(1, 0x35, 0x104, 0x8C, 0x38, 0x38, 0x4A9A, 0x4A99, 0x34, -1, 0x1000);
        if (arg4 & 2) {
            func_801409D4_ovl5(1, 0x34, 0x10, 0xA, 0, 1);
            func_801409D4_ovl5(1, 0x34, 0xA, -0x3E8, 0, 1);
        }
        if (arg4 & 1) {
            func_801409D4_ovl5(1, 0x34, 0, 0x8005, -0x3E8, 1);
        }
        func_801409D4_ovl5(1, 0x2B, 0, 0x80, 0, 0);
        func_801409D4_ovl5(1, 0x2C, 0, 0x80, 0, 0);
        return;
    }
    if (arg5 == 1) {
        func_801409D4_ovl5(1, 0x34, 0, 0x80, 0, 1);
    }
    if (arg5 == 0) {
        obj = D_801504F0 ? 0x28 : 0x29;
    } else {
        obj = D_801504F0 ? 0x2B : 0x2C;
    }
    func_801409D4_ovl5(1, obj, 0, 0x80, 0, 0);
    if (arg0 < arg3[arg2].count) {
        if (arg5 == 0) {
            obj = D_801504F0 ? 0x28 : 0x29;
        } else {
            obj = D_801504F0 ? 0x2B : 0x2C;
        }
        func_801409D4_ovl5(1, obj, 0, 0x80, 0, 0);
        D_801504F0 ^= 1;
        if (arg5 == 0) {
            obj = D_801504F0 ? 0x28 : 0x29;
        } else {
            obj = D_801504F0 ? 0x2B : 0x2C;
        }
        if (D_8016D9D4 - 4 < 2) {
            if (arg5 == 0) {
                x = 0x104;
                y = 0x46;
            } else if (arg5 == 1) {
                x = 0x104;
                y = 0x8C;
            } else {
                return;
            }
        } else {
            if (arg5 != 0) {
                return;
            }
            x = 0x104;
            y = 0x78;
        }
        id = *(arg3[arg2].ids + arg0);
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
        func_801390A8_ovl5(1, obj, x, y, 0x38, 0x38, n * 2 + 0x4AAE, n * 2 + 0x4AAD, -1, -1, 0x1000);
        if (arg4 & 2) {
            func_801409D4_ovl5(1, obj, 0x10, 0xA, 0, 0);
            func_801409D4_ovl5(1, obj, 0xA, -0x3E8, 0, 0);
        }
        if (arg4 & 1) {
            func_801409D4_ovl5(1, obj, 0, 0x8005, -0x3E8, 0);
        }
    }
}
