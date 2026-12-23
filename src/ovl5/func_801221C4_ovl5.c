#include "common.h"

typedef struct {
    s8 unk0;
    u8 unk1;
    s16 count;
    s16 ids[9];
} Team; /* 0x16 bytes */

#ifndef TARGET_PC /* on PC, port_decls.h declares Stable, the rows of D_800A9990 that D_800A99B4 points into */
typedef struct {
    s16 id;
    char name[0x36];
} Stable; /* 0x38 bytes */
#endif

typedef struct { s32 n; f32 x; f32 y; f32 unkC; f32 unk10; } Arg;

void func_801390A8_ovl5(s32, s32, s32, s32, s32, s32, s16, s16, s32, s32, s32);
void func_8013AB54_ovl5(s32, s32, s32, s32, s32, s32, char *, s32, s32, s32);
#ifdef TARGET_PC
/* PC: the definition's types (group D's section of port_decls.h declares the same): its two values are
 * pointer-wide integers. */
s32 func_801409D4_ovl5(s32 layer, s32 n, s32 op, intptr_t value1, intptr_t value2, s32 which);
#else
s32 func_801409D4_ovl5();
#endif
void bcopy(void *, void *, s32);
s32 func_8003D7C0(char *);
#ifdef TARGET_PC
/* PC: D_800A99B4 is the count (+0x24) of D_800A9990's row 0, and the N64 code reaches the rows' names (+0x26) through
 * it; the PC reaches them through the rows. The N64 C calls func_80036AD0 (the game's sprintf) without a
 * declaration. */
extern Stable D_800A9990[12];
s32 func_80036AD0(char *buf, char *fmt, ...);
#else
extern Stable D_800A99B4[];
#endif

static inline void copystr(char *src, char *dst) {
    bcopy(src, dst, func_8003D7C0(src) + 1);
}


void func_801221C4_ovl5(s32 arg0, Team *arg1, u8 arg2, s32 arg3) {
    char name[0x20];
    Arg a;
    s32 text = 0x3A;
    s32 arrow;
    s32 x;
    s32 y;
    s32 dx;

    if (arg2 != 0) {
        text = 0x39;
    }
    arrow = (arg2 != 0) ? 0x3D : 0x3F;
    if (arg1[arg0].unk0 < 0) {
        func_80036AD0(name, "Edit Work%d", arg0 ? 2 : 1);
    } else {
#ifdef TARGET_PC
        /* PC: the row's name, as above. */
        copystr(D_800A9990[arg1[arg0].unk0].name, name);
#else
        copystr(D_800A99B4[arg1[arg0].unk0].name, name);
#endif
    }
    x = 0x58;
    y = 0x4B;
    if (arg3 & 4) {
        func_801409D4_ovl5(0, text, 0x12, 5, 0, 0);
        func_801409D4_ovl5(1, arrow, 0x12, 5, 0, 0);
        func_801409D4_ovl5(1, arrow + 1, 0x12, 5, 0, 0);
    } else {
        func_8013AB54_ovl5(0, text, x, y, 8, 0xC, name, 0x1025, -1, -1);
        func_801409D4_ovl5(0, text, 8, 0xFF91FF20, 0, 0);
        func_801409D4_ovl5(0, text, 0x10, 0xA, 0, 0);
        func_801390A8_ovl5(1, arrow, x - 0x3C, y, 0x10, 0x10, 0x49EC, 0x49EB, -1, -1, 0);
        func_801390A8_ovl5(1, arrow + 1, x + 0x3C, y, 0x10, 0x10, 0x49EE, 0x49ED, -1, -1, 0);
        func_801409D4_ovl5(1, arrow, 0x10, 0xA, 0, 0);
        func_801409D4_ovl5(1, arrow + 1, 0x10, 0xA, 0, 0);
    }
    a.n = 5;
    dx = (arg3 & 8) ? 100 : 0;
    if (arg3 & 0x10) {
        dx = -100;
    }
    if (dx != 0) {
        if (arg3 & 4) {
            a.x = x - dx;
            a.y = y;
#ifdef TARGET_PC
            /* PC: func_801409D4_ovl5 takes its two values as pointer-wide integers (group D's section of
             * port_decls.h), so the addresses pass whole. */
            func_801409D4_ovl5(0, text, 0xB, (intptr_t)&a, 0, 0);
#else
            func_801409D4_ovl5(0, text, 0xB, &a, 0, 0);
#endif
            a.x = x - 0x3C - dx;
#ifdef TARGET_PC
            /* PC: as above. */
            func_801409D4_ovl5(1, arrow, 0xB, (intptr_t)&a, 0, 0);
#else
            func_801409D4_ovl5(1, arrow, 0xB, &a, 0, 0);
#endif
            a.x = x + 0x3C - dx;
#ifdef TARGET_PC
            /* PC: as above. */
            func_801409D4_ovl5(1, arrow + 1, 0xB, (intptr_t)&a, 0, 0);
#else
            func_801409D4_ovl5(1, arrow + 1, 0xB, &a, 0, 0);
#endif
        }
        if (arg3 & 2) {
            a.x = x;
            a.y = y;
            func_801409D4_ovl5(0, text, 2, (s32)(a.x + dx), (s32)a.y, 0);
#ifdef TARGET_PC
            /* PC: as above. */
            func_801409D4_ovl5(0, text, 0xB, (intptr_t)&a, 0, 0);
#else
            func_801409D4_ovl5(0, text, 0xB, &a, 0, 0);
#endif
            a.x = x - 0x3C;
            func_801409D4_ovl5(1, arrow, 2, (s32)(a.x + dx), (s32)a.y, 0);
#ifdef TARGET_PC
            /* PC: as above. */
            func_801409D4_ovl5(1, arrow, 0xB, (intptr_t)&a, 0, 0);
#else
            func_801409D4_ovl5(1, arrow, 0xB, &a, 0, 0);
#endif
            a.x = x + 0x3C;
            func_801409D4_ovl5(1, arrow + 1, 2, (s32)(a.x + dx), (s32)a.y, 0);
#ifdef TARGET_PC
            /* PC: as above. */
            func_801409D4_ovl5(1, arrow + 1, 0xB, (intptr_t)&a, 0, 0);
#else
            func_801409D4_ovl5(1, arrow + 1, 0xB, &a, 0, 0);
#endif
        }
    }
}
