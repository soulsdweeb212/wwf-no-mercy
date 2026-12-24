#include "common.h"

typedef struct {
    s8 pad0[0x304];
    u16 unk304;
} Man;

#ifdef TARGET_PC
/* PC: the fields of the scene (port_decls.h's Ovl5Scene) that this file uses, where Ovl5Scene has them:
 * its page rows and pointers are larger on the PC. */
typedef struct {
    s8 pad0[0x490];    /* N64 +0x000 */
    s32 unk258;        /* N64 +0x258 */
    s32 unk25C;        /* N64 +0x25C */
    s8 pad260[0x20C];  /* N64 +0x260 */
    char unk46C[0x48]; /* N64 +0x46C */
    u16 unk4B4;        /* N64 +0x4B4 */
    u8 unk4B6;         /* N64 +0x4B6 */
    s8 pad4B7[0x9];    /* N64 +0x4B7 */
    Man *unk4BC;       /* N64 +0x4BC */
    s32 *unk4C0;       /* N64 +0x4C0 */
    s32 unk4C4;        /* N64 +0x4C4 */
} Scene;
_Static_assert(offsetof(Scene, unk258) == OVL5_SCENE_PC_OFFSET(0x258) &&
                   offsetof(Scene, unk25C) == OVL5_SCENE_PC_OFFSET(0x25C) &&
                   offsetof(Scene, unk46C) == OVL5_SCENE_PC_OFFSET(0x46C) &&
                   offsetof(Scene, unk4B4) == OVL5_SCENE_PC_OFFSET(0x4B4) &&
                   offsetof(Scene, unk4B6) == OVL5_SCENE_PC_OFFSET(0x4B6) &&
                   offsetof(Scene, unk4BC) == OVL5_SCENE_PC_OFFSET(0x4BC) &&
                   offsetof(Scene, unk4C0) == OVL5_SCENE_PC_OFFSET(0x4C0) &&
                   offsetof(Scene, unk4C4) == OVL5_SCENE_PC_OFFSET(0x4C4),
               "Scene follows Ovl5Scene");
#else
typedef struct {
    s8 pad0[0x258];
    s32 unk258;
    s32 unk25C;
    s8 pad260[0x20C];
    char unk46C[0x48];
    u16 unk4B4;
    u8 unk4B6;
    s8 pad4B7[5];
    Man *unk4BC;
    s32 *unk4C0;
    s32 unk4C4;
} Scene;
#endif

typedef struct { s32 n; f32 x; f32 y; f32 unkC; f32 unk10; } Arg;

char *func_8011B38C_ovl5(s32, char *);
char *func_8011B46C_ovl5(s32, char *);
void func_8013AB54_ovl5(s32, s32, s32, s32, s32, s32, char *, s32, s32, s32);
#ifdef TARGET_PC
/* PC: func_801409D4_ovl5 with its definition's types (group D's section of port_decls.h declares the same): its two
 * values are pointer-wide integers. The N64 C calls func_80036AD0 (the game's sprintf) without a declaration; this is
 * its definition's. */
s32 func_801409D4_ovl5(s32 layer, s32 n, s32 op, intptr_t value1, intptr_t value2, s32 which);
s32 func_80036AD0(char *buf, char *fmt, ...);
#else
s32 func_801409D4_ovl5();
#endif
extern s32 D_801479A8;
extern s32 D_801479AC;
extern s32 D_801504F4;
extern s32 D_8016DA2C;

void func_80123318_ovl5(Scene *arg0, u8 arg1) {
    char buf[0x20];
    Arg a;
    s32 y;
    s32 id;

    if (arg0 == NULL) {
        D_801479A8 = -1;
        D_801479AC = -1;
        if (func_801409D4_ovl5(0, 0x3B, 0x16, 0, 0, 0) != 0) {
            func_801409D4_ovl5(0, 0x3B, 0xF, 5, 0, 0);
            func_801409D4_ovl5(1, 0x2D, 0xF, 5, 0, 0);
            func_801409D4_ovl5(1, 0x2E, 0xF, 5, 0, 0);
            func_801409D4_ovl5(1, 2, 0xF, 5, 0, 0);
            func_801409D4_ovl5(1, 2, 0xA, 0x3E8, 0, 0);
            if (arg1 != 0) {
                func_801409D4_ovl5(1, 0x39, 0xF, 5, 0, 0);
                func_801409D4_ovl5(1, 0x3A, 0xF, 5, 0, 0);
                func_801409D4_ovl5(1, 0x2F, 0xF, 5, 0, 0);
                func_801409D4_ovl5(1, 0x30, 0xF, 5, 0, 0);
                func_801409D4_ovl5(1, 0x31, 0xF, 5, 0, 0);
            }
        }
        return;
    }
    if (D_801479A8 == -1 && D_801479AC == -1) {
        D_801504F4 = 5;
        D_801479A8 = arg0->unk258;
        D_801479AC = arg0->unk25C;
        arg0->unk4BC->unk304 |= 1;
        arg0->unk4C4 = 4;
    } else {
        id = arg0->unk258;
        if (id != D_801479A8 || arg0->unk25C != D_801479AC) {
            D_801479A8 = id;
            D_801479AC = arg0->unk25C;
            D_801504F4 = 10;
        }
    }
    if (D_801504F4 != 0) {
        if (D_801504F4 == 10) {
            a.n = 4;
            a.x = 0.5f;
            a.y = 0.5f;
            if (func_801409D4_ovl5(0, 0x3B, 0x16, 0, 0, 0) != 0) {
#ifdef TARGET_PC
                /* PC: func_801409D4_ovl5 takes its two values as pointer-wide integers (group D's section of
                 * port_decls.h), so the addresses pass whole. */
                func_801409D4_ovl5(0, 0x3B, 0xE, (intptr_t)&a, 0, 0);
#else
                func_801409D4_ovl5(0, 0x3B, 0xE, &a, 0, 0);
#endif
                func_801409D4_ovl5(0, 0x3B, 0xF, a.n, 0, 0);
#ifdef TARGET_PC
                /* PC: as above. */
                func_801409D4_ovl5(1, 0x2D, 0xE, (intptr_t)&a, 0, 0);
#else
                func_801409D4_ovl5(1, 0x2D, 0xE, &a, 0, 0);
#endif
                func_801409D4_ovl5(1, 0x2D, 0xF, a.n, 0, 0);
#ifdef TARGET_PC
                /* PC: as above. */
                func_801409D4_ovl5(1, 0x2E, 0xE, (intptr_t)&a, 0, 0);
#else
                func_801409D4_ovl5(1, 0x2E, 0xE, &a, 0, 0);
#endif
                func_801409D4_ovl5(1, 0x2E, 0xF, a.n, 0, 0);
#ifdef TARGET_PC
                /* PC: as above. */
                func_801409D4_ovl5(1, 2, 0xE, (intptr_t)&a, 0, 0);
#else
                func_801409D4_ovl5(1, 2, 0xE, &a, 0, 0);
#endif
                func_801409D4_ovl5(1, 2, 0xF, a.n, 0, 0);
                if (arg1 != 0 || func_801409D4_ovl5(1, 0x39, 0x16, 0, 0, 0) != 0) {
#ifdef TARGET_PC
                    /* PC: as above. */
                    func_801409D4_ovl5(1, 0x39, 0xE, (intptr_t)&a, 0, 0);
#else
                    func_801409D4_ovl5(1, 0x39, 0xE, &a, 0, 0);
#endif
                    func_801409D4_ovl5(1, 0x39, 0xF, a.n, 0, 0);
#ifdef TARGET_PC
                    /* PC: as above. */
                    func_801409D4_ovl5(1, 0x3A, 0xE, (intptr_t)&a, 0, 0);
#else
                    func_801409D4_ovl5(1, 0x3A, 0xE, &a, 0, 0);
#endif
                    func_801409D4_ovl5(1, 0x3A, 0xF, a.n, 0, 0);
#ifdef TARGET_PC
                    /* PC: as above. */
                    func_801409D4_ovl5(1, 0x2F, 0xE, (intptr_t)&a, 0, 0);
#else
                    func_801409D4_ovl5(1, 0x2F, 0xE, &a, 0, 0);
#endif
                    func_801409D4_ovl5(1, 0x2F, 0xF, a.n, 0, 0);
#ifdef TARGET_PC
                    /* PC: as above. */
                    func_801409D4_ovl5(1, 0x30, 0xE, (intptr_t)&a, 0, 0);
#else
                    func_801409D4_ovl5(1, 0x30, 0xE, &a, 0, 0);
#endif
                    func_801409D4_ovl5(1, 0x30, 0xF, a.n, 0, 0);
#ifdef TARGET_PC
                    /* PC: as above. */
                    func_801409D4_ovl5(1, 0x31, 0xE, (intptr_t)&a, 0, 0);
#else
                    func_801409D4_ovl5(1, 0x31, 0xE, &a, 0, 0);
#endif
                    func_801409D4_ovl5(1, 0x31, 0xF, a.n, 0, 0);
                }
            }
            if (D_8016DA2C != 0) {
                D_801504F4 = 3;
            }
        }
        if (D_801504F4 == 2) {
            func_8013AB54_ovl5(0, 0x3B, 0x52, 0xC8, 0x10, 0x10, arg0->unk46C, 0x1025, -1, -1);
            y = arg1 ? 0xC0 : 0xC8;
            func_8013AB54_ovl5(1, 0x2D, 0x96, y, 0xC, 0xE, func_8011B38C_ovl5(arg0->unk4B6, buf), 5, -1, -1);
            func_8013AB54_ovl5(1, 0x2E, 0xC8, y, 0xC, 0xE, func_8011B46C_ovl5(arg0->unk4B4, buf), 5, -1, 0x2D);
            func_801409D4_ovl5(1, 0x2D, 8, 0xFFC8C800, 0, 0);
            func_801409D4_ovl5(1, 0x2E, 8, 0xFFC8C800, 0, 0);
            a.x = 0.5f;
            a.y = 0.5f;
#ifdef TARGET_PC
            /* PC: as above. */
            func_801409D4_ovl5(0, 0x3B, 6, (intptr_t)&a.x, (intptr_t)&a.y, 0);
            func_801409D4_ovl5(1, 0x2D, 6, (intptr_t)&a.x, (intptr_t)&a.y, 0);
            func_801409D4_ovl5(1, 0x2E, 6, (intptr_t)&a.x, (intptr_t)&a.y, 0);
            func_801409D4_ovl5(1, 0x31, 6, (intptr_t)&a.x, (intptr_t)&a.y, 0);
            func_801409D4_ovl5(1, 2, 6, (intptr_t)&a.x, (intptr_t)&a.y, 0);
#else
            func_801409D4_ovl5(0, 0x3B, 6, &a.x, &a.y, 0);
            func_801409D4_ovl5(1, 0x2D, 6, &a.x, &a.y, 0);
            func_801409D4_ovl5(1, 0x2E, 6, &a.x, &a.y, 0);
            func_801409D4_ovl5(1, 0x31, 6, &a.x, &a.y, 0);
            func_801409D4_ovl5(1, 2, 6, &a.x, &a.y, 0);
#endif
            if (arg1 != 0) {
#ifdef TARGET_PC
                /* PC: as above. */
                func_801409D4_ovl5(1, 0x39, 6, (intptr_t)&a.x, (intptr_t)&a.y, 0);
                func_801409D4_ovl5(1, 0x3A, 6, (intptr_t)&a.x, (intptr_t)&a.y, 0);
                func_801409D4_ovl5(1, 0x2F, 6, (intptr_t)&a.x, (intptr_t)&a.y, 0);
                func_801409D4_ovl5(1, 0x30, 6, (intptr_t)&a.x, (intptr_t)&a.y, 0);
#else
                func_801409D4_ovl5(1, 0x39, 6, &a.x, &a.y, 0);
                func_801409D4_ovl5(1, 0x3A, 6, &a.x, &a.y, 0);
                func_801409D4_ovl5(1, 0x2F, 6, &a.x, &a.y, 0);
                func_801409D4_ovl5(1, 0x30, 6, &a.x, &a.y, 0);
#endif
                func_80036AD0(buf, "%d", arg0->unk25C + 1);
                func_8013AB54_ovl5(1, 0x31, 0xD6, y + 0x10, 0xC, 0xE, buf, 5, -1, -1);
            }
            func_801409D4_ovl5(1, 0x3B, 0, 0x80, 0, 0);
            if ((D_801479A8 & 0x7FFF) > 0xA00) {
                func_801409D4_ovl5(1, 2, 8, 0xFFFF2060, 0, 0);
                func_801409D4_ovl5(1, 0x3B, 8, 0xFFCE0815, 0, 0);
            } else {
                func_801409D4_ovl5(1, 2, 8, 0xFF91FF20, 0, 0);
                func_801409D4_ovl5(1, 0x3B, 8, 0xFF08CE15, 0, 0);
            }
        }
        if (D_801504F4 == 1) {
            a.n = 4;
            a.x = 1.0f;
            a.y = 1.0f;
#ifdef TARGET_PC
            /* PC: as above. */
            func_801409D4_ovl5(0, 0x3B, 0xE, (intptr_t)&a, 0, 0);
#else
            func_801409D4_ovl5(0, 0x3B, 0xE, &a, 0, 0);
#endif
            func_801409D4_ovl5(0, 0x3B, 0x10, a.n, 0, 0);
#ifdef TARGET_PC
            /* PC: as above. */
            func_801409D4_ovl5(1, 0x2D, 0xE, (intptr_t)&a, 0, 0);
#else
            func_801409D4_ovl5(1, 0x2D, 0xE, &a, 0, 0);
#endif
            func_801409D4_ovl5(1, 0x2D, 0x10, a.n, 0, 0);
#ifdef TARGET_PC
            /* PC: as above. */
            func_801409D4_ovl5(1, 0x2E, 0xE, (intptr_t)&a, 0, 0);
#else
            func_801409D4_ovl5(1, 0x2E, 0xE, &a, 0, 0);
#endif
            func_801409D4_ovl5(1, 0x2E, 0x10, a.n, 0, 0);
#ifdef TARGET_PC
            /* PC: as above. */
            func_801409D4_ovl5(1, 2, 0xE, (intptr_t)&a, 0, 0);
#else
            func_801409D4_ovl5(1, 2, 0xE, &a, 0, 0);
#endif
            func_801409D4_ovl5(1, 2, 0x10, a.n, 0, 0);
            func_801409D4_ovl5(1, 2, 0, 5, 0xC8, 0);
            if (arg1 != 0) {
#ifdef TARGET_PC
                /* PC: as above. */
                func_801409D4_ovl5(1, 0x39, 0xE, (intptr_t)&a, 0, 0);
#else
                func_801409D4_ovl5(1, 0x39, 0xE, &a, 0, 0);
#endif
                func_801409D4_ovl5(1, 0x39, 0x10, a.n, 0, 0);
#ifdef TARGET_PC
                /* PC: as above. */
                func_801409D4_ovl5(1, 0x3A, 0xE, (intptr_t)&a, 0, 0);
#else
                func_801409D4_ovl5(1, 0x3A, 0xE, &a, 0, 0);
#endif
                func_801409D4_ovl5(1, 0x3A, 0x10, a.n, 0, 0);
#ifdef TARGET_PC
                /* PC: as above. */
                func_801409D4_ovl5(1, 0x2F, 0xE, (intptr_t)&a, 0, 0);
#else
                func_801409D4_ovl5(1, 0x2F, 0xE, &a, 0, 0);
#endif
                func_801409D4_ovl5(1, 0x2F, 0x10, a.n, 0, 0);
#ifdef TARGET_PC
                /* PC: as above. */
                func_801409D4_ovl5(1, 0x30, 0xE, (intptr_t)&a, 0, 0);
#else
                func_801409D4_ovl5(1, 0x30, 0xE, &a, 0, 0);
#endif
                func_801409D4_ovl5(1, 0x30, 0x10, a.n, 0, 0);
#ifdef TARGET_PC
                /* PC: as above. */
                func_801409D4_ovl5(1, 0x31, 0xE, (intptr_t)&a, 0, 0);
#else
                func_801409D4_ovl5(1, 0x31, 0xE, &a, 0, 0);
#endif
                func_801409D4_ovl5(1, 0x31, 0x10, a.n, 0, 0);
            }
            a.n = 10;
            a.x = 0.0f;
            a.y = 1.0f;
#ifdef TARGET_PC
            /* PC: as above. */
            func_801409D4_ovl5(1, 0x3B, 6, (intptr_t)&a.x, (intptr_t)&a.y, 0);
#else
            func_801409D4_ovl5(1, 0x3B, 6, &a.x, &a.y, 0);
#endif
            a.x = 6.0f;
            a.y = 0.5f;
#ifdef TARGET_PC
            /* PC: as above. */
            func_801409D4_ovl5(1, 0x3B, 0xE, (intptr_t)&a, 0, 0);
#else
            func_801409D4_ovl5(1, 0x3B, 0xE, &a, 0, 0);
#endif
            func_801409D4_ovl5(1, 0x3B, 0, 0x8005, 0x1F4, 0);
            func_801409D4_ovl5(1, 0x3B, 0xF, a.n + 5, 0, 0);
        }
        D_801504F4--;
    }
}
