#include "common.h"

#ifdef TARGET_PC
/* PC: a page row of the scene is port_decls.h's Ovl5Page. */
typedef Ovl5Page Entry;
#else
typedef struct Entry {
    s32 unk0;
    struct Entry *unk4;
} Entry;
#endif

#ifdef TARGET_PC
/* PC: the fields of the scene (port_decls.h's Ovl5Scene) that this file uses, where Ovl5Scene has them:
 * its page rows and pointers are larger on the PC. */
typedef struct {
    u8 pad0[0x18];   /* N64 +0x000 */
    Entry *unk18;    /* N64 +0x018 */
    u8 pad1C[0x470]; /* N64 +0x01C */
    s32 unk258;      /* N64 +0x258 */
    s32 unk25C;      /* N64 +0x25C */
} Scene;
_Static_assert(offsetof(Scene, unk18) == OVL5_SCENE_PC_OFFSET(0x18) &&
                   offsetof(Scene, unk258) == OVL5_SCENE_PC_OFFSET(0x258) &&
                   offsetof(Scene, unk25C) == OVL5_SCENE_PC_OFFSET(0x25C),
               "Scene follows Ovl5Scene");
#else
typedef struct {
    u8 pad0[0x18];
    Entry *unk18;
    u8 pad1C[0x23C];
    s32 unk258;
    s32 unk25C;
} Scene;
#endif

typedef struct { s32 n; f32 x; f32 y; f32 unkC; f32 unk10; } Arg;

void func_80138FF4_ovl5(void);
void func_8011D1A4_ovl5(s32, s32, s32, s32);
void func_801390A8_ovl5(s32, s32, s32, s32, s32, s32, s16, s16, s32, s32, s32);
void func_8013AB54_ovl5(s32, s32, s32, s32, s32, s32, char *, s32, s32, s32);
#ifdef TARGET_PC
/* PC: the definitions' types of func_8013B0D8_ovl5 (its text is u8 *, its picture and palette ids s16) and
 * func_801409D4_ovl5 (its two values are pointer-wide integers), which group D's section of port_decls.h declares the
 * same. port_decls.h declares func_8000A888 (it returns u8 *). The N64 C calls func_80036AD0 (the game's sprintf)
 * without a declaration; this is its definition's. */
void func_8013B0D8_ovl5(s32 layer, s32 index, s32 x, s32 y, s32 width, s32 height, u8 *text, u32 flags, s32 pictureX,
                        s32 pictureY, s32 pictureWidth, s32 pictureHeight, s16 file, s16 palette, s32 parent,
                        s32 brother);
s32 func_801409D4_ovl5(s32 layer, s32 n, s32 op, intptr_t value1, intptr_t value2, s32 which);
s32 func_80036AD0(char *buf, char *fmt, ...);
#else
void func_8013B0D8_ovl5(s32, s32, s32, s32, s32, s32, char *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
s32 func_801409D4_ovl5(s32, s32, s32, s32, s32, s32);
char *func_8000A888(s32, s32);
#endif
extern s32 D_801504FC;
extern s32 D_80150618;
extern s32 D_8015061C;
extern s8 D_8015064C[6];
extern u8 D_80150652;
extern s32 D_80147990[];

void func_80124AA4_ovl5(Scene *arg0) {
    Arg a;
    char buf[0x20];
    char *labels[6] = {
        "Profile/Music", "Appearance", "Moves", "Fighting Style", "Parameter", "Ally/Enemy",
    };
    s32 i;
    s32 x;
    s32 y;

    func_80138FF4_ovl5();
    func_8011D1A4_ovl5(0, 0x32, 0x140, 0xA0);
    for (i = 0; i < 6; i++) {
        D_8015064C[i] = 1;
    }
    D_801504FC = 6;
    D_80150652 = (arg0->unk258 & 0x8000) != 0;
    arg0->unk258 &= 0x7FFF;
    D_80150618 &= 0x7FFF;
    if (arg0->unk258 <= 0xA00 || arg0->unk258 == D_80150618) {
        for (i = 2; i < 6; i++) {
            D_8015064C[i] = -1;
        }
    }
    if (D_80150652 != 0) {
        arg0->unk18->unk0 = D_801504FC;
    } else {
        arg0->unk18->unk0 = 0;
    }
    func_80036AD0(buf, "Type%d", D_8015061C + 1);
    func_8013AB54_ovl5(1, 0, 0x2D, 0x37, 9, 0xC, buf, 9, -1, -1);
    func_80036AD0(buf, "%s", func_8000A888(D_80150618, D_8015061C));
    func_8013AB54_ovl5(1, 1, 0x50, 0x37, 9, 0xC, buf, 9, 0, -1);
    func_801409D4_ovl5(1, 0, 8, D_80147990[D_8015061C], 0, 1);
    if (D_80150652 != 0) {
        func_80036AD0(buf, "Type ALL", arg0->unk25C + 1);
        func_8013AB54_ovl5(1, 2, 0xB9, 0x37, 9, 0xC, buf, 9, -1, 0);
        func_80036AD0(buf, "No Data");
        func_8013AB54_ovl5(1, 3, 0xF0, 0x37, 9, 0xC, buf, 9, 2, -1);
    } else {
        func_80036AD0(buf, "Type%d", arg0->unk25C + 1);
        func_8013AB54_ovl5(1, 2, 0xB9, 0x37, 9, 0xC, buf, 9, -1, 0);
        func_80036AD0(buf, "%s", func_8000A888(arg0->unk258, arg0->unk25C));
        func_8013AB54_ovl5(1, 3, 0xDC, 0x37, 9, 0xC, buf, 9, 2, -1);
        func_801409D4_ovl5(1, 2, 8, D_80147990[arg0->unk25C], 0, 1);
    }
    func_801409D4_ovl5(1, 0, 0x10, 0xA, 0, 3);
    for (i = 0; i < 12; i++) {
        x = i % 2 * 140 + 90;
        y = i / 2 * 20 + 75;
#ifdef TARGET_PC
        /* PC: the definition reads the text as u8 (above); the characters pass as they are. */
        if (i == 0) {
            func_8013B0D8_ovl5(1, i + 4, x, y, 10, 10, (u8 *)labels[i / 2], 5, 0, 0, 100, 12,
                               0x4A10, 0x4A0F, -1, -1);
        } else {
            func_8013B0D8_ovl5(1, i + 4, x, y, 10, 10, (u8 *)labels[i / 2], 5, 0, 0, 100, 12,
                               0x4A10, 0x4A0F, -1, 4);
        }
#else
        if (i == 0) {
            func_8013B0D8_ovl5(1, i + 4, x, y, 10, 10, labels[i / 2], 5, 0, 0, 100, 12,
                               0x4A10, 0x4A0F, -1, -1);
        } else {
            func_8013B0D8_ovl5(1, i + 4, x, y, 10, 10, labels[i / 2], 5, 0, 0, 100, 12,
                               0x4A10, 0x4A0F, -1, 4);
        }
#endif
        if (D_8015064C[i / 2] == -1) {
            func_801409D4_ovl5(1, i + 4, 8, 0xFFAFAFAF, 0, 0);
        }
    }
#ifdef TARGET_PC
    /* PC: as above. */
    func_8013B0D8_ovl5(1, 0x16, i % 2 * 140 + 90, i / 2 * 20 + 75, 10, 12, (u8 *)"Decision", 5, 0, 0, 0x40, 0x10,
                       0x4A24, 0x4A23, -1, -1);
#else
    func_8013B0D8_ovl5(1, 0x16, i % 2 * 140 + 90, i / 2 * 20 + 75, 10, 12, "Decision", 5, 0, 0, 0x40, 0x10,
                       0x4A24, 0x4A23, -1, -1);
#endif
    for (i = 0; i < 6; i++) {
        x = 160;
        y = i * 20 + 75;
        func_801390A8_ovl5(1, i + 0x10, x, y, 0x10, 0x10, 0x49B1, 0x49B0, -1, -1, 0x1000);
        func_801409D4_ovl5(1, i + 0x10, 0x28, 5, 0, 0);
        if (D_8015064C[i] == 1) {
            func_801409D4_ovl5(1, i + 0x10, 0x10, 0xA, 0, 0);
        } else {
            func_801409D4_ovl5(1, i + 0x10, 7, 0xFF, 0, 0);
        }
    }
    func_801409D4_ovl5(1, 4, 0x10, 0xA, 0, 3);
    func_801409D4_ovl5(1, 0x16, 0x10, 0xA, 0, 0);
    if (arg0->unk18->unk0 != D_801504FC) {
        func_801409D4_ovl5(1, 0x16, 8, 0xFFAFAFAF, 0, 0);
    }
    a.n = 2;
    a.x = 90.0f;
    a.y = arg0->unk18->unk0 * 20.0f + 75.0f;
    func_801390A8_ovl5(0, 0xA, a.x, a.y, 0x80, 0x20, 0x4A02, 0x4A01, -1, -1, 1);
    func_801409D4_ovl5(0, 0xA, 9, 0xFF00FF00, 0, 0);
    func_801409D4_ovl5(0, 0xA, 0x1A, 0, 0, 0);
    func_801409D4_ovl5(0, 0xA, 0, 5, 100, 0);
}
