#include "common.h"

typedef struct Work Work;

#ifdef TARGET_PC
/* PC: the definition's types (group D's section of port_decls.h declares the same): its two values are
 * pointer-wide integers. */
s32 func_801409D4_ovl5(s32 layer, s32 n, s32 op, intptr_t value1, intptr_t value2, s32 which);
#else
s32 func_801409D4_ovl5();
#endif
u8 func_8011CFD8_ovl5(Work *, s32);
extern u16 D_80147454[8];
extern u16 D_80147464[8];
extern u16 D_80150340[2][32];

u8 func_8011CB7C_ovl5(Work *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    u16 pal[12];
    s32 i;
    s32 ofs;
    u8 r = func_8011CFD8_ovl5(arg0, arg1);

    switch (arg1) {
    case 4:
        if (r & 1) {
#ifdef TARGET_PC
            /* PC: func_801409D4_ovl5 takes its two values as pointer-wide integers (group D's section of
             * port_decls.h), so the addresses pass whole. */
            func_801409D4_ovl5(1, 0x1C, 0x1E, (intptr_t)D_80147454, 8, 0);
#else
            func_801409D4_ovl5(1, 0x1C, 0x1E, D_80147454, 8, 0);
#endif
        }
        break;
    case 7:
        if (r & 1) {
#ifdef TARGET_PC
            /* PC: as above. */
            func_801409D4_ovl5(1, 0x1C, 0x1E, (intptr_t)D_80147464, 8, 0);
#else
            func_801409D4_ovl5(1, 0x1C, 0x1E, D_80147464, 8, 0);
#endif
        }
        break;
    case 10:
    case 14:
    case 15:
        if (r & 1) {
            pal[0] = D_80150340[0][0];
            pal[11] = D_80150340[0][31];
            ofs = arg2 * 10;
            for (i = 1; i < 11; i++) {
                pal[i] = D_80150340[0][i + ofs];
            }
#ifdef TARGET_PC
            /* PC: as above. */
            func_801409D4_ovl5(1, 0x1C, 0x1E, (intptr_t)pal, 12, 0);
#else
            func_801409D4_ovl5(1, 0x1C, 0x1E, pal, 12, 0);
#endif
        }
        break;
    case 11:
    case 12:
    case 16:
    case 17:
    case 18:
    case 19:
        if (r & 1) {
            pal[0] = D_80150340[0][0];
            pal[11] = D_80150340[0][31];
            ofs = arg2 * 10;
            for (i = 1; i < 11; i++) {
                pal[i] = D_80150340[0][i + ofs];
            }
#ifdef TARGET_PC
            /* PC: as above. */
            func_801409D4_ovl5(1, 0x1C, 0x1E, (intptr_t)pal, 12, 0);
#else
            func_801409D4_ovl5(1, 0x1C, 0x1E, pal, 12, 0);
#endif
        }
        if (r & 2) {
            pal[0] = D_80150340[1][0];
            pal[11] = D_80150340[1][31];
            ofs = arg3 * 10;
            for (i = 1; i < 11; i++) {
                pal[i] = D_80150340[1][i + ofs];
            }
#ifdef TARGET_PC
            /* PC: as above. */
            func_801409D4_ovl5(1, 0x1D, 0x1E, (intptr_t)pal, 12, 0);
#else
            func_801409D4_ovl5(1, 0x1D, 0x1E, pal, 12, 0);
#endif
        }
        break;
    }
    if (arg4 > 0) {
        if (r & 1) {
            if (func_801409D4_ovl5(1, arg4, 0x16, 0, 0, 0) != 0) {
                func_801409D4_ovl5(1, arg4, 10, -500, 0, 0);
                func_801409D4_ovl5(1, 0x1C, 10, -2000, 0, 0);
                func_801409D4_ovl5(1, arg4, 0x11, 10, 0, 1);
            } else {
                func_801409D4_ovl5(1, arg4, 0, 5, -500, 0);
                func_801409D4_ovl5(1, 0x1C, 0, 5, -2000, 0);
                func_801409D4_ovl5(1, arg4, 0x10, 10, 0, 1);
                func_801409D4_ovl5(1, arg4, 0x1F, 5, 0, 1);
            }
        } else {
            func_801409D4_ovl5(1, arg4, 0, 0x80, 0, 1);
        }
    }
    if (arg5 > 0) {
        if (r & 2) {
            if (func_801409D4_ovl5(1, arg5, 0x16, 0, 0, 0) != 0) {
                func_801409D4_ovl5(1, arg5, 10, -500, 0, 0);
                func_801409D4_ovl5(1, 0x1D, 10, -2000, 0, 0);
                func_801409D4_ovl5(1, arg5, 0x11, 10, 0, 1);
            } else {
                func_801409D4_ovl5(1, arg5, 0, 5, -500, 0);
                func_801409D4_ovl5(1, 0x1D, 0, 5, -2000, 0);
                func_801409D4_ovl5(1, arg5, 0x10, 10, 0, 1);
                func_801409D4_ovl5(1, arg5, 0x1F, 5, 0, 1);
            }
        } else {
            func_801409D4_ovl5(1, arg5, 0, 0x80, 0, 1);
        }
    }
    return r;
}
