#include "common.h"

#ifdef TARGET_PC
/* PC: a page row of the scene is port_decls.h's Ovl5Page. */
typedef Ovl5Page Entry;
#else
typedef struct Entry {
    s32 unk0;
    struct Entry *unk4;
    char pad8[0xC];
} Entry;
#endif

typedef struct {
    char pad0[0x254];
    f32 unk254;
    f32 unk258;
    f32 unk25C;
    s32 unk260;
    char pad264[0x4B];
    s8 unk2AF;
    char pad2B0[0x58];
    s32 unk308;
} Man;

#ifdef TARGET_PC
/* PC: the fields of the scene (port_decls.h's Ovl5Scene) that this file uses, where Ovl5Scene has them:
 * its page rows and pointers are larger on the PC. */
typedef struct {
    s32 unk0;           /* N64 +0x000 */
    char pad4[0x14];    /* N64 +0x004 */
    Entry *unk18;       /* N64 +0x018 */
    Entry *unk1C;       /* N64 +0x01C */
    Entry unk20[0x1C];  /* N64 +0x020 */
    char pad250[0x8];   /* N64 +0x250 */
    s32 unk258;         /* N64 +0x258 */
    s32 unk25C;         /* N64 +0x25C */
    char pad260[0x1D];  /* N64 +0x260 */
    char unk27D[0x23F]; /* N64 +0x27D */
    Man *unk4BC;        /* N64 +0x4BC */
    s32 *unk4C0;        /* N64 +0x4C0 */
    s32 unk4C4;         /* N64 +0x4C4 */
    char pad4C8[0x7FE]; /* N64 +0x4C8 */
    u8 unkCC6;          /* N64 +0xCC6 */
} Scene;
_Static_assert(offsetof(Scene, unk18) == OVL5_SCENE_PC_OFFSET(0x18) &&
                   offsetof(Scene, unk1C) == OVL5_SCENE_PC_OFFSET(0x1C) &&
                   offsetof(Scene, unk20) == OVL5_SCENE_PC_OFFSET(0x20) &&
                   offsetof(Scene, unk258) == OVL5_SCENE_PC_OFFSET(0x258) &&
                   offsetof(Scene, unk25C) == OVL5_SCENE_PC_OFFSET(0x25C) &&
                   offsetof(Scene, unk27D) == OVL5_SCENE_PC_OFFSET(0x27D) &&
                   offsetof(Scene, unk4BC) == OVL5_SCENE_PC_OFFSET(0x4BC) &&
                   offsetof(Scene, unk4C0) == OVL5_SCENE_PC_OFFSET(0x4C0) &&
                   offsetof(Scene, unk4C4) == OVL5_SCENE_PC_OFFSET(0x4C4) &&
                   offsetof(Scene, unkCC6) == OVL5_SCENE_PC_OFFSET(0xCC6),
               "Scene follows Ovl5Scene");
#else
typedef struct {
    s32 unk0;
    char pad4[0x14];
    Entry *unk18;
    Entry *unk1C;
    Entry unk20[0x1C];
    char pad250[8];
    s32 unk258;
    s32 unk25C;
    char pad260[0x1D];
    char unk27D[0x23F];
    Man *unk4BC;
    s32 *unk4C0;
    s32 unk4C4;
    char pad4C8[0x7FE];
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

s32 func_80036AD0(u8 *, u8 *, ...);
void func_8011BE74_ovl5(s32, s32, u8 *);
void func_8011D1A4_ovl5(s32, s32, s32, s32);
void func_80138FF4_ovl5(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801390A8_ovl5 */
void func_801390A8_ovl5(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
#endif
void func_8013AB54_ovl5(s32, s32, s32, s32, s32, s32, u8 *, s32, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8013B0D8_ovl5 and func_801409D4_ovl5 */
void func_8013B0D8_ovl5(s32, s32, s32, s32, s32, s32, u8 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
s32 func_801409D4_ovl5();
#endif
extern s32 D_801056DC;
extern s32 D_80147474[];
extern u8 D_80147488;
extern u8 D_8014BDBC[]; /* "Type%d" */
extern u8 D_8014BDC4[]; /* "%s" */
extern u8 D_8014BE38[]; /* "Body" */
extern u8 D_8014BE40[]; /* "Head" */
extern s32 D_80150310;
extern s32 D_80150314;
extern s32 D_80150318;
extern u8 D_8015033C;
extern s32 D_801503C4;
extern s32 D_801503C8;
extern u8 D_8016D9D8;
extern s32 D_8016DA2C;

void func_8010B690_ovl5(Scene *arg0) {
    Arg pos;
    u8 buf[0x20];
    s32 i;

    func_80138FF4_ovl5();
    D_80150314 = 0x10;
    D_80150310 = 0;
    D_80150318 = 0x11;
    func_8011D1A4_ovl5(0, 0x50, 0x140, 0x75);
    if (arg0->unk0 == 1 && arg0->unk258 < 0xA00) {
        D_8015033C = 1;
    } else {
        D_8015033C = 0;
    }
    func_8011BE74_ovl5(4, arg0->unk4BC->unk2AF, buf);
    D_801503C8 = buf[1];
    func_8013B0D8_ovl5(1, 0, 0x46, 0x69, 0xC, 0xA, D_8014BE38, 5, 0, 1, 0x5A, 4, 0x4A10, 0x4A0F, -1, -1);
    func_8013B0D8_ovl5(1, 1, 0x46, 0x73, 0xC, 0xA, D_8014BE40, 5, 0, 1, 0x5A, 4, 0x4A10, 0x4A0F, -1, 0);
    func_8013B0D8_ovl5(1, 2, 0x46, 0x7D, 0xC, 0xA, "Face", 5, 0, 1, 0x5A, 4, 0x4A10, 0x4A0F, -1, 0);
    func_8013B0D8_ovl5(1, 3, 0x46, 0x87, 0xC, 0xA, "Hair", 5, 0, 1, 0x5A, 4, 0x4A10, 0x4A0F, -1, 0);
    func_8013B0D8_ovl5(1, 4, 0x46, 0x91, 0xC, 0xA, "Facial Hair", 5, 0, 1, 0x5A, 4, 0x4A10, 0x4A0F, -1, 0);
    func_8013B0D8_ovl5(1, 5, 0x46, 0x9B, 0xC, 0xA, "Masks/Etc", 5, 0, 1, 0x5A, 4, 0x4A10, 0x4A0F, -1, 0);
    func_8013B0D8_ovl5(1, 6, 0x46, 0xA5, 0xC, 0xA, "Hats/Caps", 5, 0, 1, 0x5A, 4, 0x4A10, 0x4A0F, -1, 0);
    func_8013B0D8_ovl5(1, 7, 0x46, 0xAF, 0xC, 0xA, "Ring Attire", 5, 0, 1, 0x5A, 4, 0x4A10, 0x4A0F, -1, 0);
    func_8013B0D8_ovl5(1, 8, 0x46, 0xB9, 0xC, 0xA, "Upper Body", 5, 0, 1, 0x5A, 4, 0x4A10, 0x4A0F, -1, 0);
    func_8013B0D8_ovl5(1, 9, 0xFA, 0x69, 0xC, 0xA, "Tattoo", 5, 0, 1, 0x5A, 4, 0x4A10, 0x4A0F, -1, 0);
    func_8013B0D8_ovl5(1, 10, 0xFA, 0x73, 0xC, 0xA, "Gloves", 5, 0, 1, 0x5A, 4, 0x4A10, 0x4A0F, -1, 0);
    func_8013B0D8_ovl5(1, 11, 0xFA, 0x7D, 0xC, 0xA, "Wrist Band", 5, 0, 1, 0x5A, 4, 0x4A10, 0x4A0F, -1, 0);
    func_8013B0D8_ovl5(1, 12, 0xFA, 0x87, 0xC, 0xA, "Elbow Pad", 5, 0, 1, 0x5A, 4, 0x4A10, 0x4A0F, -1, 0);
    func_8013B0D8_ovl5(1, 13, 0xFA, 0x91, 0xC, 0xA, "Knee Pad", 5, 0, 1, 0x5A, 4, 0x4A10, 0x4A0F, -1, 0);
    func_8013B0D8_ovl5(1, 14, 0xFA, 0x9B, 0xC, 0xA, "Feet", 5, 0, 0, 0x5A, 4, 0x4A10, 0x4A0F, -1, 0);
    if (D_801503C8 == 2) {
        func_801409D4_ovl5(1, 4, 8, 0xFF7F7F7F, 0, 0);
    }
    func_8013B0D8_ovl5(1, 15, 0xFA, 0xAF, 9, 0xA, "Entrance Attire", 5, 0, 1, 0x5A, 4, 0x4A10, 0x4A0F, -1, 0);
    func_8013B0D8_ovl5(1, 16, 0xFA, 0xB9, 9, 0xA, "Weapons/Props", 5, 0, 1, 0x5A, 4, 0x4A10, 0x4A0F, -1, 0);
    func_801409D4_ovl5(1, 0, 0x10, 0xA, 0, 3);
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
    if (func_801409D4_ovl5(0, 0x36, 0x16, 0, 0, 0) == 0) {
        func_80036AD0(buf, D_8014BDBC, arg0->unk25C + 1);
        func_8013AB54_ovl5(0, 0x36, 0x50, 0x5A, 0xC, 0xC, buf, 5, -1, -1);
        func_801409D4_ovl5(0, 0x36, 0x10, 0xA, 0, 0);
        func_80036AD0(buf, D_8014BDC4, arg0->unk27D);
        func_8013AB54_ovl5(0, 0x35, 0xA0, 0x5A, 0xC, 0xC, buf, 5, -1, -1);
        func_801409D4_ovl5(0, 0x35, 0x10, 0xA, 0, 0);
        func_801409D4_ovl5(0, 0x36, 8, D_80147474[arg0->unk25C], 0, 0);
        func_801409D4_ovl5(0, 0x35, 8, D_80147474[arg0->unk25C], 0, 0);
    }
    if (arg0->unk0 != 7) {
        if (func_801409D4_ovl5(0, 0x2B, 0x16, 0, 0, 0) == 0) {
            func_801409D4_ovl5(0, 0x2B, 2, 0xFA, 0xDA, 0);
            func_801409D4_ovl5(0, 0x2B, 0x10, 0xA, 0, 0);
            func_801409D4_ovl5(0, 0x33, 2, 0x116, 0xDA, 0);
            func_801409D4_ovl5(0, 0x33, 0x10, 0xA, 0, 0);
        }
        if (D_8015033C != 0) {
            if (func_801409D4_ovl5(0, 0x2F, 0x16, 0, 0, 0) == 0) {
                func_801409D4_ovl5(0, 0x2F, 2, 0xB4, 0xDA, 0);
                func_801409D4_ovl5(0, 0x2F, 0x10, 0xA, 0, 0);
                func_801409D4_ovl5(0, 0x4C, 2, 0xD0, 0xDA, 0);
                func_801409D4_ovl5(0, 0x4C, 0x10, 0xA, 0, 0);
            }
        }
    }
    for (i = 0; i < 6; i++) {
        if (i == 1) {
            func_801409D4_ovl5(0, i + 0x17, 8, 0xFF404040, 0, 0);
            func_801409D4_ovl5(0, i + 0x1D, 8, 0xFFA0A0A0, 0, 0);
        } else {
            func_801409D4_ovl5(0, i + 0x17, 8, 0xFFA0A0A0, 0, 0);
            func_801409D4_ovl5(0, i + 0x1D, 8, 0xFF404040, 0, 0);
        }
    }
    func_801409D4_ovl5(0, 0x23, 0x19, 0, 0, 3);
    func_801409D4_ovl5(0, 0x24, 0x19, 1, 0, 0);
    arg0->unk4BC->unk254 = 0.0f;
    arg0->unk4BC->unk258 = 55.0f;
    arg0->unk4BC->unk25C = -650.0f;
    arg0->unk4BC->unk260 = 0x8E3;
    if (arg0->unk18->unk0 == 15 || arg0->unk18->unk0 == 16) {
        arg0->unk4C4 = 0x80;
        arg0->unk4BC->unk308 = 0x80;
    } else {
        arg0->unk4C4 = 4;
    }
    if (arg0->unk18->unk0 == 15) {
        D_801056DC = 1;
    } else if (arg0->unk18->unk0 == 16) {
        D_801056DC = 3;
    } else {
        D_801056DC = 0;
    }
    pos.n = 2;
    if (arg0->unk18->unk0 < 9) {
        pos.x = 70.0f;
        pos.y = arg0->unk18->unk0 * 10 + 105;
    } else if (arg0->unk18->unk0 < 15) {
        pos.x = 250.0f;
        pos.y = (arg0->unk18->unk0 - 9) * 10 + 105;
    } else {
        pos.x = 250.0f;
        pos.y = (arg0->unk18->unk0 - 8) * 10 + 105;
    }
    func_801390A8_ovl5(0, 0xA, pos.x, pos.y, 0x5A, 0x14, 0x4A02, 0x4A01, -1, -1, 1);
    func_801409D4_ovl5(0, 0xA, 9, 0xFF00FF00, 0, 0);
    func_801409D4_ovl5(0, 0xA, 0x1A, 0, 0, 0);
    func_801409D4_ovl5(0, 0xA, 0, 5, 0x64, 0);
    D_801503C4 = 2;
    D_8016D9D8 = arg0->unkCC6 == 0;
    if (D_8016D9D8 != 0) {
        func_801409D4_ovl5(0, 0x4A, 0x13, 0xA, 0, 0);
    } else {
        func_801409D4_ovl5(0, 0x4A, 0x12, 5, 0, 0);
    }
    D_8016DA2C = 0xA;
    D_80147488 = 1;
}
