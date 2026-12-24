#include "common.h"

#ifdef TARGET_PC
/* PC: the fields of the scene (port_decls.h's Ovl5Scene) that this file uses, where Ovl5Scene has them:
 * its page rows and pointers are larger on the PC. */
typedef struct {
    s32 unk0;        /* N64 +0x000 */
    u8 pad4[0x6FC];  /* N64 +0x004 */
    s32 *unk4C0;     /* N64 +0x4C0 */
    u8 pad4C4[0x10]; /* N64 +0x4C4 */
    s32 unk4D4;      /* N64 +0x4D4 */
    s8 unk4D8;       /* N64 +0x4D8 */
} Scene;
_Static_assert(offsetof(Scene, unk4C0) == OVL5_SCENE_PC_OFFSET(0x4C0) &&
                   offsetof(Scene, unk4D4) == OVL5_SCENE_PC_OFFSET(0x4D4) &&
                   offsetof(Scene, unk4D8) == OVL5_SCENE_PC_OFFSET(0x4D8),
               "Scene follows Ovl5Scene");
#else
typedef struct {
    s32 unk0;
    u8 pad4[0x4BC];
    s32 *unk4C0;
    u8 pad4C4[0x10];
    s32 unk4D4;
    s8 unk4D8;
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
    s32 x;
    s32 y;
} Pt;

s32 func_80036AD0(u8 *, char *, ...);
u8 *func_80130DF0_ovl5(s32, u8 *);
u8 func_80138EF8_ovl5(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8010783C_ovl5 (group A's section) */
void func_8010783C_ovl5(s32);
#endif
void func_8012FF2C_ovl5(s32, void *);
void func_801390A8_ovl5(s32, s32, s32, s32, s32, s32, s16, s16, s32, s32, s32);
void func_8013A690_ovl5(s32, s32, s32, s32);
void func_8013AB54_ovl5(s32, s32, s32, s32, s32, s32, u8 *, s32, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8013B0D8_ovl5 */
void func_8013B0D8_ovl5(s32, s32, s32, s32, s32, s32, u8 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
#endif
void func_8013BB54_ovl5(s32, s32, s32, s32, s32, s32, u32 *, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8013DCA4_ovl5 and func_801409D4_ovl5 */
void func_8013DCA4_ovl5(s32, s32, s32, s32, s32);
s32 func_801409D4_ovl5();
#endif
extern u8 D_801507B2;
extern u8 D_801507B3;
extern s32 D_801507B4;
extern u8 D_801507B8;
extern s32 D_801507BC;
extern s8 D_801507C5;

/* Page 16 (the shop): builds the screen. */
void func_8012E778_ovl5(Scene *arg0) {
    Arg pos;
    u8 buf[0x20];
    u32 colors[4] = { 0xC84E00FF, 0x644E00FF, 0x644E00FF, 0xC84E00FF };
    f32 sx;
    f32 sy;
    s32 i;

    if (func_80138EF8_ovl5()) {
        arg0->unk0 = 6;
        func_8010783C_ovl5(0);
        func_8013A690_ovl5(0, 0, 0x4997, 0x4996);
        func_801409D4_ovl5(0, 0, 0x10, 0xA, 100, 0);
        func_801409D4_ovl5(0, 0, 0, 0, 0, 0);
        func_801409D4_ovl5(0, 8, 0, 0, -100, 1);
        func_801409D4_ovl5(0, 0x37, 0, 0x8000, -100, 0);
        func_801409D4_ovl5(0, 0x38, 0, 0x8000, -100, 0);
        func_801409D4_ovl5(0, 4, 0, 0, -100, 0);
        func_801409D4_ovl5(0, 5, 0, 0x8000, -100, 0);
        func_801409D4_ovl5(0, 6, 0, 0x8000, -100, 0);
        func_801409D4_ovl5(0, 7, 0, 0x8000, -100, 0);
        D_801507B2 = arg0->unk4D8 * 10;
        func_8012FF2C_ovl5(D_801507C5, arg0);
        pos.n = 10;
        pos.x = 0.0f;
        pos.y = 68.0f;
#ifdef TARGET_PC
        /* PC: func_801409D4_ovl5 takes its two values as pointer-wide integers (port_decls.h), so
         * the addresses pass whole. */
        func_801409D4_ovl5(0, 4, 0xB, (intptr_t)&pos, 0, 0);
        func_801409D4_ovl5(0, 5, 0xB, (intptr_t)&pos, 0, 0);
#else
        func_801409D4_ovl5(0, 4, 0xB, &pos, 0, 0);
        func_801409D4_ovl5(0, 5, 0xB, &pos, 0, 0);
#endif
        pos.y = 208.0f;
#ifdef TARGET_PC
        /* PC: as above. */
        func_801409D4_ovl5(0, 6, 0xB, (intptr_t)&pos, 0, 0);
#else
        func_801409D4_ovl5(0, 6, 0xB, &pos, 0, 0);
#endif
        pos.x = 320.0f;
        pos.y = 68.0f;
#ifdef TARGET_PC
        /* PC: as above. */
        func_801409D4_ovl5(0, 7, 0xB, (intptr_t)&pos, 0, 0);
#else
        func_801409D4_ovl5(0, 7, 0xB, &pos, 0, 0);
#endif
        pos.x = 320.0f;
        pos.y = 140.0f;
#ifdef TARGET_PC
        /* PC: as above. */
        func_801409D4_ovl5(0, 4, 0xE, (intptr_t)&pos, 0, 0);
#else
        func_801409D4_ovl5(0, 4, 0xE, &pos, 0, 0);
#endif
        pos.x = 320.0f;
        pos.y = 1.0f;
#ifdef TARGET_PC
        /* PC: as above. */
        func_801409D4_ovl5(0, 5, 0xE, (intptr_t)&pos, 0, 0);
        func_801409D4_ovl5(0, 6, 0xE, (intptr_t)&pos, 0, 0);
#else
        func_801409D4_ovl5(0, 5, 0xE, &pos, 0, 0);
        func_801409D4_ovl5(0, 6, 0xE, &pos, 0, 0);
#endif
        pos.x = 1.0f;
        pos.y = 140.0f;
#ifdef TARGET_PC
        /* PC: as above. */
        func_801409D4_ovl5(0, 7, 0xE, (intptr_t)&pos, 0, 0);
#else
        func_801409D4_ovl5(0, 7, 0xE, &pos, 0, 0);
#endif
        if (func_801409D4_ovl5(0, 0x17, 0x16, 0, 0, 0) == 0) {
            Pt pts[3] = { { -90, -6 }, { -30, -6 }, { 30, -6 } };

            sx = 0.95f;
            sy = 0.8f;
            for (i = 0; i < 3; i++) {
                func_8013DCA4_ovl5(0, i + 0x17, pts[i].x + 0xA0, pts[i].y + 0x3B, 1);
                func_8013DCA4_ovl5(0, i + 0x1D, pts[i].x + 0xA0, pts[i].y + 0x3B, 1);
                func_801409D4_ovl5(0, i + 0x1D, 8, 0xFF000000, 0, 0);
#ifdef TARGET_PC
                /* PC: as above. */
                func_801409D4_ovl5(0, i + 0x1D, 6, (intptr_t)&sx, (intptr_t)&sy, 0);
#else
                func_801409D4_ovl5(0, i + 0x1D, 6, &sx, &sy, 0);
#endif
                func_801409D4_ovl5(0, i + 0x17, 0x10, 0xA, 0, 0);
                func_801409D4_ovl5(0, i + 0x1D, 0x10, 0xA, 0, 0);
            }
            func_801390A8_ovl5(0, 0x23, 0x46, 0x37, 0x4B, 0xF, 0x4A46, 0x4A45, -1, -1, 0);
            func_801390A8_ovl5(0, 0x24, 0x82, 0x37, 0x4B, 0xF, 0x4A3E, 0x4A3D, -1, 0x23, 0);
            func_801390A8_ovl5(0, 0x25, 0xBE, 0x37, 0x4B, 0xF, 0x4A4A, 0x4A49, -1, 0x23, 0);
            func_801409D4_ovl5(0, 0x23, 0x10, 0xA, 0, 0);
            func_801409D4_ovl5(0, 0x24, 0x10, 0xA, 0, 0);
            func_801409D4_ovl5(0, 0x25, 0x10, 0xA, 0, 0);
            func_801409D4_ovl5(0, 0x2D, 2, 0x1E, 0x35, 0);
            func_801409D4_ovl5(0, 0x2D, 0x10, 0xA, 0, 0);
            func_801409D4_ovl5(0, 0x2E, 2, 0xE6, 0x35, 0);
            func_801409D4_ovl5(0, 0x2E, 0x10, 0xA, 0, 0);
        }
        for (i = 0; i < 4; i++) {
            if (i == 0) {
                func_801409D4_ovl5(0, i + 0x17, 8, 0xFF404040, 0, 0);
                func_801409D4_ovl5(0, i + 0x1D, 8, 0xFFA0A0A0, 0, 0);
            } else {
                func_801409D4_ovl5(0, i + 0x17, 8, 0xFFA0A0A0, 0, 0);
                func_801409D4_ovl5(0, i + 0x1D, 8, 0xFF404040, 0, 0);
            }
        }
        func_801409D4_ovl5(0, 0x23, 0x19, 0, 0, 3);
        func_801409D4_ovl5(0, 0x23, 0x19, 1, 0, 0);
        func_801409D4_ovl5(0, 0xA, 0, 0x80, 0x3E8, 0);
        if (arg0->unk4D8 == 0) {
            D_801507B8 = 1;
        } else {
            D_801507B8 = 0;
        }
        if (func_801409D4_ovl5(1, 0, 0x16, 0, 0, 0) == 0) {
            func_8013B0D8_ovl5(1, 0, 0x50, 0x50, 0xC, 0xA, "Item", 5, 0, 0, 0x64, 0xE, 0x4A14, 0x4A13, -1, -1);
            func_801390A8_ovl5(1, 1, 0xA0, 0x50, 0x28, 0xE, 0x4A14, 0x4A13, -1, 0, 0);
            func_801390A8_ovl5(1, 2, 0xA0, 0x50, 0x18, 0x10, 0x4AA8, 0x4AA7, -1, 0, 0);
            func_801409D4_ovl5(1, 2, 0xA, -500, 0, 0);
            func_801409D4_ovl5(1, 0, 0x10, 0xA, 0, 3);
            func_8013BB54_ovl5(1, 4, 0x69, 0xBA, 0x96, 0x23, colors, -1, -1);
            func_801409D4_ovl5(1, 4, 0, 5, 0x64, 0);
            D_801507B4 = arg0->unk4D4;
            func_8013B0D8_ovl5(1, 5, 0x109, 0x50, 0xC, 0xA, func_80130DF0_ovl5(arg0->unk4D4, buf), 5, -20, 0, 0x64, 0xE, 0x4A10, 0x4A0F, -1, -1);
            func_801409D4_ovl5(1, 5, 0xA, 0x3E8, 0, 0);
            func_801390A8_ovl5(1, 3, 0xD7, 0x50, 0x18, 0x10, 0x4AA8, 0x4AA7, -1, 5, 0);
            func_801409D4_ovl5(1, 3, 0xA, -1000, 0, 0);
            func_801409D4_ovl5(1, 5, 0x10, 0xA, 0, 3);
            if (D_801507B8 == 0) {
                func_80036AD0(buf, "x %d", arg0->unk4D8);
                func_8013AB54_ovl5(1, 8, 0x11A, 0x30, 0xC, 0x10, buf, 5, -1, -1);
                func_801409D4_ovl5(1, 8, 0x10, 0xA, 0, 3);
            }
            if (D_801507B8 != 0) {
                func_80036AD0(buf, "Hello! Can I help you, Sir?");
            } else {
                func_80036AD0(buf, "All items at %2d%c discount!!", D_801507B2, '%');
            }
            func_8013AB54_ovl5(1, 0xC, 0x69, 0xC2, 0xA, 0xE, buf, 5, -1, -1);
            func_801409D4_ovl5(1, 0xC, 8, 0xFFFFFF96, 0, 0);
            func_801409D4_ovl5(1, 0xC, 0x10, 0xA, 0, 3);
        }
        func_801390A8_ovl5(1, 0xE, 0xDE, 0x82, 0x30, 0x30, 0x499B, 0x499A, -1, -1, 0);
        func_801390A8_ovl5(1, 0xF, 0x10E, 0x82, 0x30, 0x30, 0x499D, 0x499A, -1, -1, 0);
        func_801390A8_ovl5(1, 0x10, 0xDE, 0x82, 0x30, 0x30, 0x499F, 0x499E, -1, -1, 0);
        func_801390A8_ovl5(1, 0x11, 0x10E, 0x82, 0x30, 0x30, 0x49A1, 0x499E, -1, -1, 0);
        arg0->unk4C0[0] = -15;
        D_801507B3 = 0;
        D_801507BC = 0;
    }
}
