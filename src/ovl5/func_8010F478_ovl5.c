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
    char pad0[0x254];
    f32 unk254;
    f32 unk258;
    f32 unk25C;
    s32 unk260;
    char pad264[0xB4];
} Man;

#ifdef TARGET_PC
/* PC: the fields of the scene (port_decls.h's Ovl5Scene) that this file uses, where Ovl5Scene has them:
 * its page rows and pointers are larger on the PC. */
typedef struct {
    s32 unk0;          /* N64 +0x000 */
    char pad4[0x14];   /* N64 +0x004 */
    Node *unk18;       /* N64 +0x018 */
    char pad1C[0x654]; /* N64 +0x01C */
    u8 unk43C[5];      /* N64 +0x43C */
    u8 unk441[5];      /* N64 +0x441 */
    char pad446[0x7A]; /* N64 +0x446 */
    Man *unk4BC;       /* N64 +0x4BC */
    char pad4C0[0x8];  /* N64 +0x4C0 */
    s32 unk4C4[0x200]; /* N64 +0x4C4 */
    char padCC4[0x2];  /* N64 +0xCC4 */
    u8 unkCC6;         /* N64 +0xCC6 */
} Scene;
_Static_assert(offsetof(Scene, unk18) == OVL5_SCENE_PC_OFFSET(0x18) &&
                   offsetof(Scene, unk43C) == OVL5_SCENE_PC_OFFSET(0x43C) &&
                   offsetof(Scene, unk441) == OVL5_SCENE_PC_OFFSET(0x441) &&
                   offsetof(Scene, unk4BC) == OVL5_SCENE_PC_OFFSET(0x4BC) &&
                   offsetof(Scene, unk4C4) == OVL5_SCENE_PC_OFFSET(0x4C4) &&
                   offsetof(Scene, unkCC6) == OVL5_SCENE_PC_OFFSET(0xCC6),
               "Scene follows Ovl5Scene");
#else
typedef struct {
    s32 unk0;
    char pad4[0x14];
    Node *unk18;
    char pad1C[0x420];
    u8 unk43C[5];
    u8 unk441[5];
    char pad446[0x76];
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

s32 func_80036AD0(char *, char *, ...);
void func_8011D1A4_ovl5(s32, s32, s32, s32);
void func_80138FF4_ovl5(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801390A8_ovl5 */
void func_801390A8_ovl5(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
#endif
void func_8013AB54_ovl5(s32, s32, s32, s32, s32, s32, char *, s32, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801409D4_ovl5 */
s32 func_801409D4_ovl5(s32, s32, s32, s32, s32, s32);
#endif
extern char D_8014BE38[]; /* "Body" */
extern char D_8014BE40[]; /* "Head" */
extern u8 D_80147488;
extern s32 D_80150310;
extern s32 D_80150314;
extern s32 D_80150318;
extern s32 D_801503D0;
extern u8 D_801503D4;
extern u8 D_8016D9D8;
extern s32 D_8016DA2C;

void func_8010F478_ovl5(Scene *arg0) {
    Arg pos;
    char text[0x20];
    s32 i;
    s32 x;
    s32 y;
    s32 points;

    func_80138FF4_ovl5();
    D_80150310 = 10;
    D_80150314 = 19;
    D_80150318 = 10;
    if (func_801409D4_ovl5(0, 0x2F, 0x16, 0, 0, 0) != 0) {
        func_801409D4_ovl5(0, 0x2F, 0xF, 5, 0, 0);
        func_801409D4_ovl5(0, 0x4C, 0xF, 5, 0, 0);
    }
    func_8011D1A4_ovl5(0, 0x50, 0x140, 0x75);
    if (func_801409D4_ovl5(0, 0x36, 0x16, 0, 0, 0) != 0) {
        func_801409D4_ovl5(0, 0x36, 0xF, 5, 0, 0);
        func_801409D4_ovl5(0, 0x35, 0xF, 5, 0, 0);
    }
    func_8013AB54_ovl5(1, 0x14, 0x50, 0x5A, 0xA, 0xC, "Offensive Strength", 5, -1, -1);
    x = 0x3C;
    y = 0x6E;
    func_8013AB54_ovl5(1, 0, x, y, 0xA, 0xC, D_8014BE40, 5, 0x14, -1);
    func_8013AB54_ovl5(1, 1, x, y + 13, 0xA, 0xC, D_8014BE38, 5, 0x14, -1);
    func_8013AB54_ovl5(1, 2, x, y + 26, 0xA, 0xC, "Arms", 5, 0x14, -1);
    func_8013AB54_ovl5(1, 3, x, y + 39, 0xA, 0xC, "Legs", 5, 0x14, -1);
    func_8013AB54_ovl5(1, 4, x, y + 52, 0xA, 0xC, "Flying", 5, 0x14, -1);
    x = 0x64;
    points = 30;
    for (i = 0; i < 5; i++) {
        points -= *(arg0->unk43C + i);
        func_80036AD0(text, "%d", *(arg0->unk43C + i));
        func_8013AB54_ovl5(1, i + 0xA, x, y, 0xA, 0xC, text, 5, i, -1);
        y += 13;
    }
    func_8013AB54_ovl5(1, 0x15, 0xF0, 0x5A, 0xA, 0xC, "Defensive Strength", 5, -1, 0x14);
    x = 0xDC;
    y = 0x6E;
    func_8013AB54_ovl5(1, 5, x, y, 0xA, 0xC, D_8014BE40, 5, 0x15, -1);
    func_8013AB54_ovl5(1, 6, x, y + 13, 0xA, 0xC, D_8014BE38, 5, 0x15, -1);
    func_8013AB54_ovl5(1, 7, x, y + 26, 0xA, 0xC, "Arms", 5, 0x15, -1);
    func_8013AB54_ovl5(1, 8, x, y + 39, 0xA, 0xC, "Legs", 5, 0x15, -1);
    func_8013AB54_ovl5(1, 9, x, y + 52, 0xA, 0xC, "Flying", 5, 0x15, -1);
    x = 0x104;
    for (i = 0; i < 5; i++) {
        points -= *(arg0->unk441 + i);
        func_80036AD0(text, "%d", *(arg0->unk441 + i));
        func_8013AB54_ovl5(1, i + 0xF, x, y, 0xA, 0xC, text, 5, i + 5, -1);
        y += 13;
    }
    x = 0xDC;
    y = 0xB7;
    if (points < 0) {
        D_801503D4 = 1;
        points = 0;
    } else {
        D_801503D4 = 0;
    }
    func_8013AB54_ovl5(1, 0x17, x, y, 8, 0xC, "Remaining Points", 5, 0x15, -1);
    func_80036AD0(text, "%d", points);
    func_8013AB54_ovl5(1, 0x18, x + 0x3C, y, 0xA, 0xC, text, 5, 0x17, -1);
    func_801390A8_ovl5(1, 0x16, x + 0xE, y, 0x6E, 0xA, 0x4A12, 0x4A11, 0x17, -1, 0);
    func_801409D4_ovl5(1, 0x17, 0xA, -2000, 0, 0);
    func_801409D4_ovl5(1, 0x18, 0xA, -2000, 0, 0);
    func_801409D4_ovl5(1, 0x16, 0xA, -1000, 0, 0);
    func_801409D4_ovl5(1, 0x14, 0x10, 0xA, 0, 3);
    pos.n = 2;
    pos.x = arg0->unk18->cursor / 5 * 160 + 100;
    pos.y = arg0->unk18->cursor % 5 * 13 + 110;
    func_801390A8_ovl5(0, 0xA, pos.x, pos.y, 0x1E, 0x1E, 0x4A02, 0x4A01, -1, -1, 1);
    func_801409D4_ovl5(0, 0xA, 9, 0xFF00FF00, 0, 0);
    func_801409D4_ovl5(0, 0xA, 0x1A, 0, 0, 0);
    func_801409D4_ovl5(0, 0xA, 0, 5, 0x64, 0);
    for (i = 0; i < 6; i++) {
        if (i == 4) {
            func_801409D4_ovl5(0, i + 0x17, 8, 0xFF404040, 0, 0);
            func_801409D4_ovl5(0, i + 0x1D, 8, 0xFFA0A0A0, 0, 0);
        } else {
            func_801409D4_ovl5(0, i + 0x17, 8, 0xFFA0A0A0, 0, 0);
            func_801409D4_ovl5(0, i + 0x1D, 8, 0xFF404040, 0, 0);
        }
    }
    func_801409D4_ovl5(0, 0x23, 0x19, 0, 0, 3);
    func_801409D4_ovl5(0, 0x27, 0x19, 1, 0, 0);
    func_8013AB54_ovl5(1, 0x1C, 0xD0, 0xDA, 8, 0x10, "Up/Down", 5, -1, -1);
    func_801390A8_ovl5(1, 0x1A, 0xA5, 0xDA, 0x10, 0x10, 0x49E8, 0x49E7, 0x1C, -1, 0);
    func_801390A8_ovl5(1, 0x1B, 0xB4, 0xD9, 0x10, 0x10, 0x49E8, 0x49E7, 0x1C, -1, 0);
    func_801409D4_ovl5(1, 0x1B, 5, 0xB4, 0, 1);
    arg0->unk4BC->unk254 = 0.0f;
    arg0->unk4BC->unk258 = 55.0f;
    arg0->unk4BC->unk25C = -650.0f;
    arg0->unk4BC->unk260 = 0x8E3;
    *arg0->unk4C4 = 4;
    D_801503D0 = 2;
    D_8016DA2C = 0xA;
    D_8016D9D8 = arg0->unkCC6 < 2 || D_801503D4 != 0;
    if (D_8016D9D8 != 0) {
        func_801409D4_ovl5(0, 0x4A, 0x13, 0xA, 0, 0);
    } else {
        func_801409D4_ovl5(0, 0x4A, 0x12, 5, 0, 0);
        func_801409D4_ovl5(1, 0x1C, 0x10, 0xA, 0, 1);
    }
    D_80147488 = 1;
}
