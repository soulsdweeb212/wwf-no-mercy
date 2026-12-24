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
    char pad0[0x2EB];
    s8 unk2EB;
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
    char pad260[0x8];   /* N64 +0x260 */
    u8 unk268[0x15];    /* N64 +0x268 */
    u8 unk27D[0xB];     /* N64 +0x27D */
    u8 unk288[0x28];    /* N64 +0x288 */
    u16 unk2B0;         /* N64 +0x2B0 */
    u8 unk2B2;          /* N64 +0x2B2 */
    u8 unk2B3;          /* N64 +0x2B3 */
    u8 unk2B4;          /* N64 +0x2B4 */
    char pad2B5[0x20B]; /* N64 +0x2B5 */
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
                   offsetof(Scene, unk268) == OVL5_SCENE_PC_OFFSET(0x268) &&
                   offsetof(Scene, unk27D) == OVL5_SCENE_PC_OFFSET(0x27D) &&
                   offsetof(Scene, unk288) == OVL5_SCENE_PC_OFFSET(0x288) &&
                   offsetof(Scene, unk2B0) == OVL5_SCENE_PC_OFFSET(0x2B0) &&
                   offsetof(Scene, unk2B2) == OVL5_SCENE_PC_OFFSET(0x2B2) &&
                   offsetof(Scene, unk2B3) == OVL5_SCENE_PC_OFFSET(0x2B3) &&
                   offsetof(Scene, unk2B4) == OVL5_SCENE_PC_OFFSET(0x2B4) &&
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
    char pad260[8];
    u8 unk268[0x15];
    u8 unk27D[0xB];
    u8 unk288[0x28];
    u16 unk2B0;
    u8 unk2B2;
    u8 unk2B3;
    u8 unk2B4;
    char pad2B5[0x207];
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

typedef struct {
    s32 x;
    s32 y;
} Pt;

typedef struct {
    Pt v[6];
} Pts;

s32 func_80036AD0(u8 *, u8 *, ...);
s32 func_8003D7C0(u8 *);
u8 *func_8011B2CC_ovl5(s32, u8 *);
u8 *func_8011B38C_ovl5(s32, u8 *);
u8 *func_8011B46C_ovl5(s32, u8 *);
s32 func_8011B760_ovl5(s32, u8 *, s32, s16 *);
s32 func_8011B87C_ovl5(s32, u8 *, s32, s16 *);
void func_8011D1A4_ovl5(s32, s32, s32, s32);
void func_80138FF4_ovl5(void);
void func_801390A8_ovl5(s32, s32, s32, s32, s32, s32, s16, s16, s32, s32, s32);
s32 func_8013AB54_ovl5(s32, s32, s32, s32, s32, s32, u8 *, s32, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8013DCA4_ovl5 and func_801409D4_ovl5 */
void func_8013DCA4_ovl5(s32, s32, s32, s32, s32);
s32 func_801409D4_ovl5();
#endif
extern s32 D_80147474[];
extern Pts D_8014BD8C;
extern u8 D_8014BDBC[]; /* "Type%d" */
extern u8 D_8014BDC4[]; /* "%s" */
extern u8 D_8014BDC8[]; /* "Name" */
extern u8 D_8014BDD0[]; /* "Short Name" */
extern u8 D_8014BDDC[]; /* "Alias" */
extern u8 D_8014BE10[]; /* "None" */
extern s32 D_80150310;
extern s32 D_80150314;
extern s32 D_80150318;
extern u8 D_8015033C;
extern u8 D_8016D9D8;
extern s32 D_8016DA2C;

void func_80109954_ovl5(Scene *arg0) {
    Arg pos;
    u8 buf[0x20];
    u8 text[0x20];
    f32 sx;
    f32 sy;
    s32 i;
    s32 x;
    s32 y;
    s32 w;
    s32 icon;

    func_80138FF4_ovl5();
    D_80150310 = 10;
    D_80150314 = 0x11;
    D_80150318 = 8;
    func_8011D1A4_ovl5(0, 0x50, 0x140, 0x7F);
    if (arg0->unk0 == 1 && arg0->unk258 < 0xA00) {
        D_8015033C = 1;
    } else {
        D_8015033C = 0;
    }
    if (func_801409D4_ovl5(0, 0x17, 0x16, 0, 0, 0) == 0) {
        sx = 0.95f;
        sy = 0.8f;
        for (i = 0; i < 6; i++) {
            Pts pts = D_8014BD8C;

            func_8013DCA4_ovl5(0, i + 0x17, pts.v[i].x + 0xA0, pts.v[i].y + 0x3B, 0);
            func_8013DCA4_ovl5(0, i + 0x1D, pts.v[i].x + 0xA0, pts.v[i].y + 0x3B, 0);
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
        func_801409D4_ovl5(0, 0x34, 2, 0xD0, 0xDA, 0);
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
    func_8013AB54_ovl5(1, 2, 0x46, 0x69, 0xC, 0xC, D_8014BDC8, 5, -1, -1);
    func_8013AB54_ovl5(1, 3, 0x46, 0x75, 0xC, 0xC, D_8014BDD0, 5, -1, 2);
    func_8013AB54_ovl5(1, 5, 0x46, 0x81, 0xC, 0xC, D_8014BDDC, 5, -1, 2);
    func_8013AB54_ovl5(1, 4, 0x46, 0x8D, 0xC, 0xC, "Picture", 5, -1, 2);
    func_8013AB54_ovl5(1, 6, 0x46, 0x99, 0xC, 0xC, "Height", 5, -1, 2);
    func_8013AB54_ovl5(1, 7, 0x46, 0xA5, 0xC, 0xC, "Weight", 5, -1, 2);
    func_8013AB54_ovl5(1, 8, 0x46, 0xB1, 0xC, 0xC, "Music", 5, -1, 2);
    func_8013AB54_ovl5(1, 9, 0x46, 0xBD, 0xC, 0xC, "Titantron", 5, -1, 2);
    x = 0x91;
    y = 0x8E;
    for (i = 3; i < 8; i++) {
        func_801390A8_ovl5(1, i + 0xA, x + 0xA, y, 0x5A, 0xA, 0x4A10, 0x4A0F, i + 2, -1, 0);
        func_801409D4_ovl5(1, i + 0xA, 0, 0x80, 0x64, 0);
        y += 0xC;
    }
    x = 0x91;
    y = 0x69;
    w = func_8013AB54_ovl5(1, 0x12, x + 0xA, y, 9, 0xC, arg0->unk268, 0x15, 2, -1);
    if (w < 0x5B) {
        func_801390A8_ovl5(1, 0xA, x + 0xA, y + 1, 0x5A, 0xA, 0x4A10, 0x4A0F, 2, -1, 0);
    } else {
        func_801390A8_ovl5(1, 0xA, x + 0xA + ((w - 0x5A) >> 1), y + 1, w, 0xA, 0x4A10, 0x4A0F, 2, -1, 0);
    }
    w = func_8013AB54_ovl5(1, 0x13, x + 0xA, y + 0xC, 9, 0xC, arg0->unk27D, 0x15, 3, -1);
    if (w < 0x5B) {
        func_801390A8_ovl5(1, 0xB, x + 0xA, y + 0xD, 0x5A, 0xA, 0x4A10, 0x4A0F, 3, -1, 0);
    } else {
        func_801390A8_ovl5(1, 0xB, x + 0xA + ((w - 0x5A) >> 1), y + 0xD, w, 0xA, 0x4A10, 0x4A0F, 3, -1, 0);
    }
    if (func_8003D7C0(arg0->unk288) != 0) {
        w = func_8013AB54_ovl5(1, 0x14, x + 0xA, y + 0x18, 9, 0xC, arg0->unk288, 0x15, 5, -1);
    } else {
        w = func_8013AB54_ovl5(1, 0x14, x + 0xA, y + 0x18, 0xA, 0xC, D_8014BE10, 0x15, 5, -1);
    }
    if (w < 0x5B) {
        func_801390A8_ovl5(1, 0xC, x + 0xA, y + 0x19, 0x5A, 0xA, 0x4A10, 0x4A0F, 5, -1, 0);
    } else {
        func_801390A8_ovl5(1, 0xC, x + 0xA + ((w - 0x5A) >> 1), y + 0x19, w, 0xA, 0x4A10, 0x4A0F, 5, -1, 0);
    }
    func_801409D4_ovl5(1, 0xA, 0xA, 0x64, 0, 0);
    func_801409D4_ovl5(1, 0xB, 0xA, 0x64, 0, 0);
    func_801409D4_ovl5(1, 0xC, 0xA, 0x64, 0, 0);
    icon = arg0->unk4BC->unk2EB;
    if (icon < 0 || icon >= 100) {
        icon = 0;
    }
    func_8011B2CC_ovl5(icon, buf);
    func_80036AD0(text, D_8014BDC4, buf + 1);
    func_8013AB54_ovl5(1, 0x15, x + 0xA, y + 0x24, 0xA, 0xC, text, 5, 4, -1);
    func_8013AB54_ovl5(1, 0x16, x + 0xA, y + 0x30, 0xA, 0xC, func_8011B38C_ovl5(arg0->unk2B2, buf), 5, 6, -1);
    func_8013AB54_ovl5(1, 0x17, x + 0xA, y + 0x3C, 0xA, 0xC, func_8011B46C_ovl5(arg0->unk2B0, buf), 5, 7, -1);
    func_8011B760_ovl5(arg0->unk2B3, buf, 0, 0);
    func_80036AD0(text, D_8014BDC4, buf + 1);
    func_8013AB54_ovl5(1, 0x18, x + 0xA, y + 0x48, 0xA, 0xC, text, 5, 8, -1);
    func_8011B87C_ovl5(arg0->unk2B4, buf, 0, 0);
    func_80036AD0(text, D_8014BDC4, buf + 1);
    func_8013AB54_ovl5(1, 0x19, x + 0xA, y + 0x54, 0xA, 0xC, text, 5, 9, -1);
    if (w >= 0x69) {
        y += 0x18;
    }
    func_801390A8_ovl5(1, 0x1B, x + 0x64, y + 0x26, 0x50, 0x50, 0x4A96, 0x4A95, 0x15, -1, 0x1001);
    func_801390A8_ovl5(1, 0x1A, x + 0x64, y + 0x26, 0x38, 0x38, icon * 2 + 0x4AAE, icon * 2 + 0x4AAD, 0x15, -1, 0x1000);
    func_801409D4_ovl5(1, 0x1B, 8, 0xFF1E1E1E, 0, 0);
    func_801409D4_ovl5(1, 0x1B, 0xA, -0x3E8, 0, 0);
    func_801409D4_ovl5(1, 0x1A, 0xA, -0x7D0, 0, 0);
    func_801409D4_ovl5(1, 2, 0x10, 0xA, 0, 3);
    arg0->unk4C4 = 0x80;
    pos.n = 2;
    pos.x = 155.0f;
    pos.y = arg0->unk18->unk0 * 12.0f + 106.0f;
    func_801390A8_ovl5(0, 0xA, pos.x, pos.y, 0x78, 0x1E, 0x4A02, 0x4A01, -1, -1, 1);
    func_801409D4_ovl5(0, 0xA, 9, 0xFF00FF00, 0, 0);
    func_801409D4_ovl5(0, 0xA, 0x1A, 0, 0, 0);
    func_801409D4_ovl5(0, 0xA, 0, 5, 0x3E8, 0);
    sx = 1.0f;
#ifdef TARGET_PC
    /* PC: as above. */
    func_801409D4_ovl5(0, 0x31, 6, (intptr_t)&sx, (intptr_t)&sx, 0);
#else
    func_801409D4_ovl5(0, 0x31, 6, &sx, &sx, 0);
#endif
    if (arg0->unk18->unk0 == 6 || arg0->unk18->unk0 == 7) {
        if (D_8015033C != 0) {
            func_801409D4_ovl5(0, 0x31, 2, 0x6E, 0xDA, 0);
            func_801409D4_ovl5(0, 0x34, 2, 0x8A, 0xDA, 0);
        } else {
            func_801409D4_ovl5(0, 0x31, 2, 0xB4, 0xDA, 0);
            func_801409D4_ovl5(0, 0x34, 2, 0xD0, 0xDA, 0);
        }
        func_801409D4_ovl5(0, 0x31, 0x13, 0xA, 0, 0);
        func_801409D4_ovl5(0, 0x34, 0x13, 0xA, 0, 0);
    } else if (func_801409D4_ovl5(0, 0x31, 0x16, 0, 0, 0) != 0) {
        func_801409D4_ovl5(0, 0x31, 0, 0x80, 0, 0);
        func_801409D4_ovl5(0, 0x34, 0, 0x80, 0, 0);
    }
    D_8016D9D8 = arg0->unkCC6 == 0;
    if (D_8016D9D8 != 0) {
        func_801409D4_ovl5(0, 0x4A, 0x13, 0xA, 0, 0);
    } else {
        func_801409D4_ovl5(0, 0x4A, 0x12, 5, 0, 0);
    }
    for (i = 5; i < 10; i++) {
        if (arg0->unk0 == 2) {
            arg0->unk20[i].unk4 = &arg0->unk20[1];
        } else {
            arg0->unk20[i].unk4 = arg0->unk18->unk4;
        }
    }
    D_8016DA2C = 0xA;
}
