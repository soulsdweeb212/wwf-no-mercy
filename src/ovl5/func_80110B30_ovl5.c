#include "common.h"

#ifdef TARGET_PC
/* PC: a page row of the scene is port_decls.h's Ovl5Page. */
typedef Ovl5Page Node;
#else
typedef struct Node {
    s32 cursor;
    struct Node *back;
    char pad8[0xC];
} Node;
#endif

typedef struct {
    char pad0[0x304];
    u16 unk304;
    char pad306[0x12];
} Man;

#ifdef TARGET_PC
/* PC: the fields of the scene (port_decls.h's Ovl5Scene) that this file uses, where Ovl5Scene has them:
 * its page rows and pointers are larger on the PC. */
typedef struct {
    s32 unk0;          /* N64 +0x000 */
    char pad4[0x14];   /* N64 +0x004 */
    Node *unk18;       /* N64 +0x018 */
    char pad1C[0x660]; /* N64 +0x01C */
    s32 unk448[4];     /* N64 +0x448 */
    s32 unk458[4];     /* N64 +0x458 */
    u8 unk468[4];      /* N64 +0x468 */
    char pad46C[0x54]; /* N64 +0x46C */
    Man *unk4BC;       /* N64 +0x4BC */
    char pad4C0[0x8];  /* N64 +0x4C0 */
    s32 unk4C4[0x200]; /* N64 +0x4C4 */
    char padCC4[0x2];  /* N64 +0xCC4 */
    u8 unkCC6;         /* N64 +0xCC6 */
} Scene;
_Static_assert(offsetof(Scene, unk18) == OVL5_SCENE_PC_OFFSET(0x18) &&
                   offsetof(Scene, unk448) == OVL5_SCENE_PC_OFFSET(0x448) &&
                   offsetof(Scene, unk458) == OVL5_SCENE_PC_OFFSET(0x458) &&
                   offsetof(Scene, unk468) == OVL5_SCENE_PC_OFFSET(0x468) &&
                   offsetof(Scene, unk4BC) == OVL5_SCENE_PC_OFFSET(0x4BC) &&
                   offsetof(Scene, unk4C4) == OVL5_SCENE_PC_OFFSET(0x4C4) &&
                   offsetof(Scene, unkCC6) == OVL5_SCENE_PC_OFFSET(0xCC6),
               "Scene follows Ovl5Scene");
#else
typedef struct {
    s32 unk0;
    char pad4[0x14];
    Node *unk18;
    char pad1C[0x42C];
    s32 unk448[4];
    s32 unk458[4];
    u8 unk468[4];
    char pad46C[0x50];
    Man *unk4BC;
    char pad4C0[4];
    s32 unk4C4[0x200];
    char padCC4[2];
    u8 unkCC6;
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
    struct {
        s32 x;
        s32 y;
    } v[6];
} Pts6;

s32 func_801118E0_ovl5(s32, s32);
u8 *func_80111910_ovl5(s32, s32, char *);
void func_8011D1A4_ovl5(s32, s32, s32, s32);
void func_80138FF4_ovl5(void);
void func_801390A8_ovl5(s32, s32, s32, s32, s32, s32, s16, s16, s32, s32, s32);
void func_8013AB54_ovl5(s32, s32, s32, s32, s32, s32, char *, s32, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8013DCA4_ovl5 and func_801409D4_ovl5 */
void func_8013DCA4_ovl5(s32, s32, s32, s32, u8);
s32 func_801409D4_ovl5();
#endif
extern Pts6 D_8014BD8C;
extern char D_8014BE10[]; /* "None" */
extern s32 D_80150310;
extern s32 D_80150314;
extern s32 D_80150318;
extern s32 D_8016D9D4;
extern u8 D_8016D9D8;
extern s32 D_8016DA2C;

void func_80110B30_ovl5(Scene *arg0) {
    Arg pos;
    char name[0x20];
    s32 i;
    s32 x;
    s32 y;

    func_80138FF4_ovl5();
    D_80150310 = 0;
    D_80150314 = 3;
    D_80150318 = 4;
    if (func_801409D4_ovl5(0, 0x2F, 0x16, 0, 0, 0) != 0) {
        func_801409D4_ovl5(0, 0x2F, 0xF, 5, 0, 0);
        func_801409D4_ovl5(0, 0x4C, 0xF, 5, 0, 0);
    }
    if (func_801409D4_ovl5(0, 0x17, 0x16, 0, 0, 0) == 0) {
        f32 sx = 0.95f;
        f32 sy = 0.8f;

        for (i = 0; i < 6; i++) {
            Pts6 tab = D_8014BD8C;

            func_8013DCA4_ovl5(0, i + 0x17, tab.v[i].x + 0xA0, tab.v[i].y + 0x3B, 0);
            func_8013DCA4_ovl5(0, i + 0x1D, tab.v[i].x + 0xA0, tab.v[i].y + 0x3B, 0);
            func_801409D4_ovl5(0, i + 0x1D, 8, 0xFF000000, 0, 0);
#ifdef TARGET_PC
            /* PC: func_801409D4_ovl5 takes its two values as pointer-wide integers (port_decls.h), so
             * the addresses pass whole. */
            func_801409D4_ovl5(0, i + 0x1D, 6, (intptr_t)&sx, (intptr_t)&sy, 0);
#else
            func_801409D4_ovl5(0, i + 0x1D, 6, &sx, &sy, 0);
#endif
            func_801409D4_ovl5(0, i + 0x17, 0x10, 0xA, 0, 0);
            func_801409D4_ovl5(0, i + 0x1D, 0x10, 0xA, 0, 0);
        }
        func_801390A8_ovl5(0, 0x23, 0x50, 0x37, 0x4B, 0xF, 0x4A3A, 0x4A39, -1, -1, 0);
        func_801390A8_ovl5(0, 0x24, 0xA0, 0x37, 0x4B, 0xF, 0x4A3C, 0x4A3B, -1, 0x23, 0);
        func_801390A8_ovl5(0, 0x25, 0xF0, 0x37, 0x4B, 0xF, 0x4A3E, 0x4A3D, -1, 0x23, 0);
        func_801390A8_ovl5(0, 0x26, 0x50, 0x43, 0x4B, 0xF, 0x4A40, 0x4A3F, -1, 0x23, 0);
        func_801390A8_ovl5(0, 0x27, 0xA0, 0x43, 0x4B, 0xF, 0x4A42, 0x4A41, -1, 0x23, 0);
        func_801390A8_ovl5(0, 0x28, 0xF0, 0x43, 0x4B, 0xF, 0x4A44, 0x4A43, -1, 0x23, 0);
        func_801409D4_ovl5(0, 0x23, 0x10, 0xA, 0, 3);
        func_801409D4_ovl5(0, 0x2D, 2, 0x1E, 0x35, 0);
        func_801409D4_ovl5(0, 0x2D, 0x10, 0xA, 0, 0);
        func_801409D4_ovl5(0, 0x2E, 2, 0x122, 0x41, 0);
        func_801409D4_ovl5(0, 0x2E, 0x10, 0xA, 0, 0);
    }
    if (arg0->unk0 != 7) {
        if (func_801409D4_ovl5(0, 0x2B, 0x16, 0, 0, 0) == 0) {
            func_801409D4_ovl5(0, 0x2B, 2, 0xFA, 0xDA, 0);
            func_801409D4_ovl5(0, 0x2B, 0x10, 0xA, 0, 0);
            func_801409D4_ovl5(0, 0x33, 2, 0x116, 0xDA, 0);
            func_801409D4_ovl5(0, 0x33, 0x10, 0xA, 0, 0);
        }
    }
    if (arg0->unk0 == 1) {
        D_8016D9D4 = 0;
    }
    if (arg0->unk0 == 2) {
        D_8016D9D4 = 3;
    }
    func_8011D1A4_ovl5(0, 0x50, 0x140, 0x7F);
    if (func_801409D4_ovl5(0, 0x36, 0x16, 0, 0, 0) != 0) {
        func_801409D4_ovl5(0, 0x36, 0xF, 5, 0, 0);
        func_801409D4_ovl5(0, 0x35, 0xF, 5, 0, 0);
    }
    x = 0x37;
    y = 0x64;
    func_8013AB54_ovl5(1, 0, x, y, 0xA, 0xB, "Rival 1", 5, -1, -1);
    func_8013AB54_ovl5(1, 1, x, y + 0x1B, 0xA, 0xB, "Rival 2", 5, -1, 0);
    func_8013AB54_ovl5(1, 2, x, y + 0x36, 0xA, 0xB, "Rival 3", 5, -1, 0);
    func_8013AB54_ovl5(1, 3, x, y + 0x56, 8, 0xB, "Accompanied by", 5, -1, 0);
    func_801409D4_ovl5(1, 3, 8, 0xFF8282FF, 0, 0);
    x = 0x73;
    for (i = 0; i < 4; i++) {
        s32 icon = func_801118E0_ovl5(arg0->unk448[i], arg0->unk458[i]);

        func_801390A8_ovl5(1, i + 7, x, y, 0x1A, 0x1A, icon * 2 + 0x4AAE, icon * 2 + 0x4AAD, i, -1, 0x1000);
        func_801390A8_ovl5(1, i + 0xB, x, y, 0x1C, 0x1C, 0x4A94, 0x4A93, i + 7, -1, 0);
        if (i == 2) {
            y += 0x20;
        } else {
            y += 0x1B;
        }
    }
    x = 0x9B;
    y = 0x64;
    func_8013AB54_ovl5(1, 0xF, x, y, 0x24, 0xB, "Random", 6, 0, -1);
    func_8013AB54_ovl5(1, 0x10, x, y + 0x1B, 0x24, 0xB, "Random", 6, 1, -1);
    func_8013AB54_ovl5(1, 0x11, x, y + 0x36, 0x24, 0xB, "Random", 6, 2, -1);
    func_8013AB54_ovl5(1, 0x12, x, y + 0x56, 0x24, 0xB, D_8014BE10, 6, 3, -1);
    func_801390A8_ovl5(1, 0x13, x, y, 0x20, 0x1C, 0x4A94, 0x4A93, 0xF, -1, 0);
    func_801390A8_ovl5(1, 0x14, x, y + 0x1B, 0x20, 0x1C, 0x4A94, 0x4A93, 0x10, -1, 0);
    func_801390A8_ovl5(1, 0x15, x, y + 0x36, 0x20, 0x1C, 0x4A94, 0x4A93, 0x11, -1, 0);
    func_801390A8_ovl5(1, 0x16, x, y + 0x56, 0x20, 0x1C, 0x4A94, 0x4A93, 0x12, -1, 0);
    x = 0xB9;
    y = 0x5F;
    for (i = 0; i < 4; i++) {
        switch (arg0->unk468[i]) {
            case 0:
                func_80111910_ovl5(arg0->unk448[i], arg0->unk458[i], name);
                func_8013AB54_ovl5(1, i + 0x17, x, y, 9, 0xB, name, 9, i, -1);
                break;
            case 1:
                if (i == 3) {
                    func_8013AB54_ovl5(1, i + 0x17, x, y, 9, 0xB, D_8014BE10, 9, i, -1);
                } else {
                    func_8013AB54_ovl5(1, i + 0x17, x, y, 9, 0xB, "Random", 9, i, -1);
                }
                break;
        }
        if (i == 2) {
            y += 0x20;
        } else {
            y += 0x1B;
        }
    }
    x = 0x118;
    y = 0x64;
    func_8013AB54_ovl5(1, 4, x, y, 9, 0xB, "50%", 5, 0, -1);
    func_8013AB54_ovl5(1, 5, x, y + 0x1B, 9, 0xB, "30%", 5, 1, -1);
    func_8013AB54_ovl5(1, 6, x, y + 0x36, 9, 0xB, "20%", 5, 2, -1);
    func_801409D4_ovl5(1, 0, 0x10, 0xA, 0, 3);
    for (i = 0; i < 4; i++) {
        switch (arg0->unk468[i]) {
            case 0:
                func_801409D4_ovl5(1, i + 0xF, 8, 0xFF7F7F7F, 0, 0);
                break;
            case 1:
                func_801409D4_ovl5(1, i + 7, 0x18, 0, 0, 0);
                break;
        }
    }
    for (i = 0; i < 6; i++) {
        if (i == 5) {
            func_801409D4_ovl5(0, i + 0x17, 8, 0xFF404040, 0, 0);
            func_801409D4_ovl5(0, i + 0x1D, 8, 0xFFA0A0A0, 0, 0);
        } else {
            func_801409D4_ovl5(0, i + 0x17, 8, 0xFFA0A0A0, 0, 0);
            func_801409D4_ovl5(0, i + 0x1D, 8, 0xFF404040, 0, 0);
        }
    }
    func_801409D4_ovl5(0, 0x23, 0x19, 0, 0, 3);
    func_801409D4_ovl5(0, 0x28, 0x19, 1, 0, 0);
    pos.n = 2;
    pos.x = *(arg0->unk468 + arg0->unk18->cursor) * 0x28 + 0x73;
    if (arg0->unk18->cursor == 3) {
        pos.y = 186.0f;
    } else {
        pos.y = arg0->unk18->cursor % 4 * 0x1B + 0x64;
    }
    func_801390A8_ovl5(0, 0xA, pos.x, pos.y, 0x32, 0x32, 0x4A02, 0x4A01, -1, -1, 1);
    func_801409D4_ovl5(0, 0xA, 9, 0xFF00FF00, 0, 0);
    func_801409D4_ovl5(0, 0xA, 0x1A, 0, 0, 0);
    func_801409D4_ovl5(0, 0xA, 0, 5, 0x64, 0);
    *arg0->unk4C4 = 0x80;
    arg0->unk4BC->unk304 &= ~2;
    D_8016DA2C = 0xA;
    D_8016D9D8 = arg0->unkCC6 < 2;
    if (D_8016D9D8 != 0) {
        func_801409D4_ovl5(0, 0x4A, 0x13, 0xA, 0, 0);
    } else {
        func_801409D4_ovl5(0, 0x4A, 0x12, 5, 0, 0);
    }
}
