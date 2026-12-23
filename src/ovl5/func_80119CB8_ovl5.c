#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 4 uses 0x80150300 for a variable of its own; overlay 5's is D_80150300_ovl5. */
#define D_80150300 D_80150300_ovl5
#endif

#ifndef TARGET_PC /* on PC, port_decls.h declares func_801409D4_ovl5 */
s32 func_801409D4_ovl5();
#endif
void func_801390A8_ovl5(s32, s32, s32, s32, s32, s32, s16, s16, s32, s32, s32);
void func_8013AB54_ovl5(s32, s32, s32, s32, s32, s32, u8 *, s32, s32, s32);
u8 *func_8011B2CC_ovl5(s32, u8 *);
s32 func_80036AD0(u8 *, u8 *, ...);
extern u8 D_8014BDC4[];
extern u8 D_80150300;

/* Selects (arg2 != 0) or deselects icon arg0, whose id is arg1. */
void func_80119CB8_ovl5(s32 arg0, s32 arg1, u8 arg2) {
    u8 name[0x20];
    u8 text[0x20];
    f32 scale;
    s32 x;
    s32 y;

    if (arg2) {
        scale = 1.25f;
#ifdef TARGET_PC
        /* PC: func_801409D4_ovl5 takes its two values as pointer-wide integers (port_decls.h), so
         * the addresses pass whole. */
        func_801409D4_ovl5(1, arg0, 6, (intptr_t)&scale, (intptr_t)&scale, 0);
#else
        func_801409D4_ovl5(1, arg0, 6, &scale, &scale, 0);
#endif
        func_801409D4_ovl5(1, arg0, 8, -1, 0, 0);
        func_801409D4_ovl5(1, arg0, 0xA, -3000, 0, 0);
        func_801409D4_ovl5(1, arg0 + 0x19, 0, 0x80, 0, 0);
        x = arg0 % 5 * 30 + 60;
        y = arg0 / 5 * 30 + 75;
        func_801409D4_ovl5(1, 0x3A, 0x13, 3, 0, 1);
        func_801409D4_ovl5(1, 0x3A, 0xA, -5000, 0, 0);
        func_801409D4_ovl5(1, 0x3B, 0xA, -4000, 0, 0);
        func_801409D4_ovl5(1, 0x3A, 2, x, y, 1);
        scale = 1.0f;
#ifdef TARGET_PC
        /* PC: as above. */
        func_801409D4_ovl5(1, 0x3A, 6, (intptr_t)&scale, (intptr_t)&scale, 1);
#else
        func_801409D4_ovl5(1, 0x3A, 6, &scale, &scale, 1);
#endif
        func_801409D4_ovl5(1, D_80150300 + 0x32, 0, 0x80, 0, 0);
        func_801409D4_ovl5(1, D_80150300 + 0x35, 0, 0x80, 0, 0);
        D_80150300 ^= 1;
        func_801390A8_ovl5(1, D_80150300 + 0x32, 250, 135, 70, 70, arg1 * 2 + 0x4AAE, arg1 * 2 + 0x4AAD, -1, -1, 0x1000);
        func_801409D4_ovl5(1, D_80150300 + 0x32, 0, 0x8005, -2000, 0);
        func_8011B2CC_ovl5(arg1, name);
        func_80036AD0(text, D_8014BDC4, &name[1]);
        func_8013AB54_ovl5(1, D_80150300 + 0x35, 250, 90, 16, 16, text, 5, -1, -1);
        func_801409D4_ovl5(1, D_80150300 + 0x35, 0, 0x8005, -2000, 0);
    } else {
        scale = 1.0f;
#ifdef TARGET_PC
        /* PC: as above. */
        func_801409D4_ovl5(1, arg0, 6, (intptr_t)&scale, (intptr_t)&scale, 0);
#else
        func_801409D4_ovl5(1, arg0, 6, &scale, &scale, 0);
#endif
        func_801409D4_ovl5(1, arg0, 8, 0xFFAFAFAF, 0, 0);
        func_801409D4_ovl5(1, arg0, 0xA, -1000, 0, 0);
        func_801409D4_ovl5(1, arg0 + 0x19, 0, 0x8005, -2000, 0);
    }
}
