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

#ifdef TARGET_PC
/* PC: the fields of the scene (port_decls.h's Ovl5Scene) that this file uses, where Ovl5Scene has them:
 * its page rows and pointers are larger on the PC. */
typedef struct {
    s32 unk0;          /* N64 +0x000 */
    char pad4[0x14];   /* N64 +0x004 */
    Node *unk18;       /* N64 +0x018 */
    char pad1C[0x652]; /* N64 +0x01C */
    s16 unk43A;        /* N64 +0x43A */
    char pad43C[0x94]; /* N64 +0x43C */
    s32 unk4C4[6];     /* N64 +0x4C4 */
    s32 unk4DC;        /* N64 +0x4DC */
    s16 unk4E0[0x3F3]; /* N64 +0x4E0 */
    u8 unkCC6;         /* N64 +0xCC6 */
} Scene;
_Static_assert(offsetof(Scene, unk18) == OVL5_SCENE_PC_OFFSET(0x18) &&
                   offsetof(Scene, unk43A) == OVL5_SCENE_PC_OFFSET(0x43A) &&
                   offsetof(Scene, unk4C4) == OVL5_SCENE_PC_OFFSET(0x4C4) &&
                   offsetof(Scene, unk4DC) == OVL5_SCENE_PC_OFFSET(0x4DC) &&
                   offsetof(Scene, unk4E0) == OVL5_SCENE_PC_OFFSET(0x4E0) &&
                   offsetof(Scene, unkCC6) == OVL5_SCENE_PC_OFFSET(0xCC6),
               "Scene follows Ovl5Scene");
#else
typedef struct {
    s32 unk0;
    char pad4[0x14];
    Node *unk18;
    char pad1C[0x41E];
    s16 unk43A;
    char pad43C[0x88];
    s32 unk4C4[6];
    s32 unk4DC;
    s16 unk4E0[0x3F3];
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
    u8 v[13];
} Bytes13;
typedef struct {
    s32 v[13];
} Words13;

void func_80036AD0(u8 *, char *, ...);
s32 func_8003D7C0(char *);
s32 func_800D9DE8_ovl1(s32, s32, s16 *);
void func_8010DC80_ovl5(Scene *, u8, u8);
s32 func_80114FD0_ovl5(s32, u8 *, s32, s16 *);
void func_8011D1A4_ovl5(s32, s32, s32, s32);
void func_80138FF4_ovl5(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801390A8_ovl5, func_8013B0D8_ovl5 and func_801409D4_ovl5 */
void func_801390A8_ovl5(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_8013B0D8_ovl5(s32, s32, s32, s32, s32, s32, char *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
s32 func_801409D4_ovl5(s32, s32, s32, s32, s32, s32);
#endif
extern char D_8014BDC4[]; /* "%s" */
extern char D_8014BE10[]; /* "None" */
extern Bytes13 D_8014BF58;
extern Words13 D_8014BFAC;
extern u8 D_801503CC;
extern u8 D_8016D9D8;
extern s32 D_8016DA2C;

void func_8010E208_ovl5(Scene *arg0) {
    Arg pos;
    u8 name[0x20];
    u8 text[0x20];
    char *labels[13] = {
        "Stance",
        "Ring Entry",
        "Counter/Reversals",
        "Speed",
        "Submission Skills",
        "Irish Whip Evasion",
        "Recovery Rate",
        "Bleeding",
        "Reaction to Blood",
        "Endurance",
        "Turnbuckle Climbing",
        "Jumping Distance",
        "Specific Weapon",
    };
    char *choices[13][6] = {
        { "Wrestling", "Martial Arts", "Shoot", "Normal", "Women", "" },
        { "Normal", "Jump", "Over the top", "Leap Frog", "Flip Over", "Women" },
        { "Heavy", "Light-Heavy", "Martial Arts", "", "", "" },
        { "Slow", "Normal", "Fast", "", "", "" },
        { "Expert", "Normal", "Novice", "", "", "" },
        { "Yes", "No", "", "", "", "" },
        { "Slow", "Normal", "Fast", "", "", "" },
        { "Rarely", "Normal", "Often", D_8014BE10, "", "" },
        { "Panic", "Normal", "Aggression", D_8014BE10, "", "" },
        { "Weak", "Normal", "Strong", "", "", "" },
        { "Climbing", "Jump", "", "", "", "" },
        { "Shortest", "Short", "Normal", "Long", "Longest", "" },
        { "Dummy", "", "", "", "", "" },
    };
    Bytes13 rows = D_8014BF58;
    Words13 widths = D_8014BFAC;
    f32 y;
    s32 i;
    s32 j;
    s32 n;

    func_80138FF4_ovl5();
    if (func_801409D4_ovl5(0, 0x2F, 0x16, 0, 0, 0) != 0) {
        func_801409D4_ovl5(0, 0x2F, 0xF, 5, 0, 0);
        func_801409D4_ovl5(0, 0x4C, 0xF, 5, 0, 0);
    }
    func_8011D1A4_ovl5(0, 0x50, 0x140, 0x7F);
    if (func_801409D4_ovl5(0, 0x36, 0x16, 0, 0, 0) != 0) {
        func_801409D4_ovl5(0, 0x36, 0xF, 5, 0, 0);
        func_801409D4_ovl5(0, 0x35, 0xF, 5, 0, 0);
    }
    if (func_801409D4_ovl5(0, 0x17, 0x16, 0, 0, 0) == 0) {
        for (i = 0; i < 6; i++) {
            func_801409D4_ovl5(0, i + 0x17, 0x10, 0xA, 0, 0);
            func_801409D4_ovl5(0, i + 0x1D, 0x10, 0xA, 0, 0);
        }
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
    n = 13;
    for (i = 0; i < 13; i++) {
        if (i == 12) {
#ifdef TARGET_PC
            /* PC: func_8013B0D8_ovl5 takes the text as a u8 * (port_decls.h); these are chars. */
            func_8013B0D8_ovl5(1, i, 0, 0, 8, 0xC, (u8 *)labels[i], 5, 0, 1, 0x4A, 4, 0x4A14, 0x4A13, -1, -1);
#else
            func_8013B0D8_ovl5(1, i, 0, 0, 8, 0xC, labels[i], 5, 0, 1, 0x4A, 4, 0x4A14, 0x4A13, -1, -1);
#endif
        } else if (i & 1) {
#ifdef TARGET_PC
            /* PC: the text as a u8 *, as above. */
            func_8013B0D8_ovl5(1, i, 0, 0, 8, 0xC, (u8 *)labels[i], 5, 0, 1, 0x4A, 4, 0x4A10, 0x4A0F, -1, -1);
#else
            func_8013B0D8_ovl5(1, i, 0, 0, 8, 0xC, labels[i], 5, 0, 1, 0x4A, 4, 0x4A10, 0x4A0F, -1, -1);
#endif
        } else {
#ifdef TARGET_PC
            /* PC: the text as a u8 *, as above. */
            func_8013B0D8_ovl5(1, i, 0, 0, 8, 0xC, (u8 *)labels[i], 5, 0, 1, 0x4A, 4, 0x4A12, 0x4A11, -1, -1);
#else
            func_8013B0D8_ovl5(1, i, 0, 0, 8, 0xC, labels[i], 5, 0, 1, 0x4A, 4, 0x4A12, 0x4A11, -1, -1);
#endif
        }
        for (j = 0; j < 6; j++) {
            if (i == 12) {
                arg0->unk4DC = func_800D9DE8_ovl1(5, 0, arg0->unk4E0);
                func_80114FD0_ovl5(arg0->unk43A, name, arg0->unk4DC, arg0->unk4E0);
                func_80036AD0(text, D_8014BDC4, &name[1]);
                func_8013B0D8_ovl5(1, n, 0, 0, 9, 0xB, text, 5, 0, 0, widths.v[i], 0xB, 0x4A14, 0x4A13, i, -1);
                break;
            }
            if (func_8003D7C0(*(choices[i] + j)) == 0) {
                break;
            }
            if (i & 1) {
#ifdef TARGET_PC
                /* PC: the text as a u8 *, as above. */
                func_8013B0D8_ovl5(1, n, 0, 0, 9, 0xB, (u8 *)*(choices[i] + j), 5, 0, 0, widths.v[i], 0xB, 0x4A10, 0x4A0F, i, -1);
#else
                func_8013B0D8_ovl5(1, n, 0, 0, 9, 0xB, *(choices[i] + j), 5, 0, 0, widths.v[i], 0xB, 0x4A10, 0x4A0F, i, -1);
#endif
            } else {
#ifdef TARGET_PC
                /* PC: the text as a u8 *, as above. */
                func_8013B0D8_ovl5(1, n, 0, 0, 9, 0xB, (u8 *)*(choices[i] + j), 5, 0, 0, widths.v[i], 0xB, 0x4A12, 0x4A11, i, -1);
#else
                func_8013B0D8_ovl5(1, n, 0, 0, 9, 0xB, *(choices[i] + j), 5, 0, 0, widths.v[i], 0xB, 0x4A12, 0x4A11, i, -1);
#endif
            }
            n++;
        }
    }
    func_801390A8_ovl5(1, 0x39, 0, 0, 0x32, 0xA, 0x49B3, 0x49B2, -1, -1, 0);
    func_801409D4_ovl5(1, 0x39, 0x28, 0, 0, 0);
    D_801503CC = arg0->unk18->cursor >= 6;
    func_8010DC80_ovl5(arg0, D_801503CC, 1);
    pos.x = 60.0f;
    pos.y = 100.0f;
    if (D_801503CC == 0) {
        for (i = 0; i < arg0->unk18->cursor; i++) {
            pos.y += rows.v[i] * 12;
        }
    } else {
        for (i = 6; i < arg0->unk18->cursor; i++) {
            pos.y += rows.v[i] * 12;
        }
    }
    y = pos.y;
    if (rows.v[i] == 2) {
        y += 6.0f;
        pos.y = y;
    } else {
        pos.y = y; /* stored in both arms in the ROM */
    }
    func_801390A8_ovl5(0, 0xA, pos.x, pos.y, 0x5A, 0x14, 0x4A02, 0x4A01, -1, -1, 1);
    func_801409D4_ovl5(0, 0xA, 9, 0xFF00FF00, 0, 0);
    func_801409D4_ovl5(0, 0xA, 0x1A, 0, 0, 0);
    func_801409D4_ovl5(0, 0xA, 0, 5, 0x64, 0);
    for (i = 0; i < 6; i++) {
        if (i == 3) {
            func_801409D4_ovl5(0, i + 0x17, 8, 0xFF404040, 0, 0);
            func_801409D4_ovl5(0, i + 0x1D, 8, 0xFFA0A0A0, 0, 0);
        } else {
            func_801409D4_ovl5(0, i + 0x17, 8, 0xFFA0A0A0, 0, 0);
            func_801409D4_ovl5(0, i + 0x1D, 8, 0xFF404040, 0, 0);
        }
    }
    func_801409D4_ovl5(0, 0x23, 0x19, 0, 0, 3);
    func_801409D4_ovl5(0, 0x26, 0x19, 1, 0, 0);
    *arg0->unk4C4 = 0x80;
    D_8016DA2C = 0xA;
    D_8016D9D8 = arg0->unkCC6 < 2;
    if (D_8016D9D8 != 0) {
        func_801409D4_ovl5(0, 0x4A, 0x13, 0xA, 0, 0);
    } else {
        func_801409D4_ovl5(0, 0x4A, 0x12, 5, 0, 0);
    }
}
