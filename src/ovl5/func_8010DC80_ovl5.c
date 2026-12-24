#include "common.h"

#ifdef TARGET_PC
/* PC: the fields of the scene (port_decls.h's Ovl5Scene) that this file uses, where Ovl5Scene has them:
 * its page rows and pointers are larger on the PC. */
typedef struct {
    char pad0[0x65A]; /* N64 +0x000 */
    s16 unk422[1];    /* N64 +0x422 */
} Scene;
_Static_assert(offsetof(Scene, unk422) == OVL5_SCENE_PC_OFFSET(0x422),
               "Scene follows Ovl5Scene");
#else
typedef struct {
    char pad0[0x422];
    s16 unk422[1];
} Scene;
#endif

typedef struct {
    s32 n;
    f32 x;
    f32 y;
    f32 unkC;
    f32 unk10;
} Arg;

typedef struct {
    u8 v[13];
} Bytes13;
typedef struct {
    s32 v[13];
} Words13;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_801409D4_ovl5 */
s32 func_801409D4_ovl5();
#endif
extern Bytes13 D_8014BF58;
extern Bytes13 D_8014BF68;
extern Words13 D_8014BF78;
extern Words13 D_8014BFAC;
extern s32 D_8016DA2C;

void func_8010DC80_ovl5(Scene *arg0, u8 arg1, u8 arg2) {
    Arg pos;
    Bytes13 rows = D_8014BF58;
    Bytes13 counts = D_8014BF68;
    Words13 ids = D_8014BF78;
    Words13 widths = D_8014BFAC;
    s32 x = 0x3C;
    s32 first;
    s32 last;
    s32 first2;
    s32 last2;
    s32 dy;
    s32 y;
    s32 w;
    s32 i;
    s32 j;

    pos.n = 8;
    if (arg1 == 0) {
        first = 0;
        last = 5;
        first2 = 6;
        last2 = 0xC;
        dy = -0x70;
        func_801409D4_ovl5(1, 0x39, 2, 0xA0, 0xC3, 0);
        func_801409D4_ovl5(1, 0x39, 5, 0, 0, 0);
    } else {
        first = 6;
        last = 0xC;
        first2 = 0;
        last2 = 5;
        dy = 0x70;
        func_801409D4_ovl5(1, 0x39, 2, 0xA0, 0x59, 0);
        func_801409D4_ovl5(1, 0x39, 5, 0xB4, 0, 0);
    }
    if (func_801409D4_ovl5(1, 0x39, 0x16, 0, 0, 0) == 0) {
        func_801409D4_ovl5(1, 0x39, 0x10, 0xA, 0, 0);
    }
    if (arg2 != 0) {
        dy = 0;
    }
    y = 0x64;
    for (i = first; i <= last; i++) {
        f32 px = x; /* set before row, otherwise GCC does not take it out of the loop */
        u8 *row = &rows.v[i];

        pos.x = px;
        pos.y = y + (*row - 1) * 6;
        func_801409D4_ovl5(1, i, 2, x, (s32)(pos.y + dy), 0);
#ifdef TARGET_PC
        /* PC: func_801409D4_ovl5 takes its two values as pointer-wide integers (port_decls.h), so
         * the addresses pass whole. */
        func_801409D4_ovl5(1, i, 0xB, (intptr_t)&pos, 0, 0);
#else
        func_801409D4_ovl5(1, i, 0xB, &pos, 0, 0);
#endif
        w = widths.v[i];
        for (j = 0; j < counts.v[i]; j++) {
            if (rows.v[i] == 2) {
                s32 col;

                pos.y = y + j / 3 * 12;
                col = j % 3 * (w + 2) + 0x4B;
                pos.x = x + col + ((w - 0x3E) >> 1);
            } else {
                s32 col = j * (w + 2) + 0x4B;

                pos.x = x + col + ((w - 0x3E) >> 1);
                pos.y = y;
            }
            func_801409D4_ovl5(1, ids.v[i] + j, 2, (s32)pos.x, (s32)(pos.y + dy), 0);
#ifdef TARGET_PC
            /* PC: as above. */
            func_801409D4_ovl5(1, ids.v[i] + j, 0xB, (intptr_t)&pos, 0, 0);
#else
            func_801409D4_ovl5(1, ids.v[i] + j, 0xB, &pos, 0, 0);
#endif
        }
        if (i != 0xC) {
            func_801409D4_ovl5(1, i, 8, 0xFF7F7F7F, 0, 2);
            func_801409D4_ovl5(1, ids.v[i] + arg0->unk422[i], 8, -1, 0, 0);
        }
        func_801409D4_ovl5(1, i, 0x10, 0xA, 0, 1);
        y += rows.v[i] * 12;
    }
    for (i = first2; i <= last2; i++) {
        func_801409D4_ovl5(1, i, 0xF, 5, 0, 1);
    }
    D_8016DA2C = 0xA;
}
