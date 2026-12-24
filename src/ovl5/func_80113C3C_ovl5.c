#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 4 uses 0x80150400 for a variable of its own; overlay 5's is D_80150400_ovl5. */
#define D_80150400 D_80150400_ovl5
#endif

typedef struct {
    char pad0[0x254];
    f32 unk254;
    f32 unk258;
    f32 unk25C;
    s32 unk260;
    char pad264[0x8C];
    s16 unk2F0;
} Man;

#ifdef TARGET_PC
/* PC: the fields of the scene (port_decls.h's Ovl5Scene) that this file uses, where Ovl5Scene has them:
 * its page rows and pointers are larger on the PC. */
typedef struct {
    char pad0[0x4E8];   /* N64 +0x000 */
    u16 unk2B0;         /* N64 +0x2B0 */
    u8 unk2B2;          /* N64 +0x2B2 */
    char pad2B3[0x20D]; /* N64 +0x2B3 */
    Man *unk4BC;        /* N64 +0x4BC */
    s32 *unk4C0;        /* N64 +0x4C0 */
    s32 unk4C4;         /* N64 +0x4C4 */
} Scene;
_Static_assert(offsetof(Scene, unk2B0) == OVL5_SCENE_PC_OFFSET(0x2B0) &&
                   offsetof(Scene, unk2B2) == OVL5_SCENE_PC_OFFSET(0x2B2) &&
                   offsetof(Scene, unk4BC) == OVL5_SCENE_PC_OFFSET(0x4BC) &&
                   offsetof(Scene, unk4C0) == OVL5_SCENE_PC_OFFSET(0x4C0) &&
                   offsetof(Scene, unk4C4) == OVL5_SCENE_PC_OFFSET(0x4C4),
               "Scene follows Ovl5Scene");
#else
typedef struct {
    char pad0[0x2B0];
    u16 unk2B0;
    u8 unk2B2;
    char pad2B3[0x209];
    Man *unk4BC;
    s32 *unk4C0;
    s32 unk4C4;
} Scene;
#endif

typedef struct { s32 n; f32 x; f32 y; f32 unkC; f32 unk10; } Arg;
typedef struct { s32 x; s32 y; } Point;

void func_8011D1A4_ovl5(s32, s32, s32, s32);
s16 func_80114568_ovl5(s32);
u8 *func_8011B38C_ovl5(s32, u8 *);
u8 *func_8011B46C_ovl5(s32, u8 *);
void func_801390A8_ovl5(s32, s32, s32, s32, s32, s32, s16, s16, s32, s32, s32);
void func_8013AB54_ovl5(s32, s32, s32, s32, s32, s32, u8 *, s32, s32, s32);
void func_8013C4B4_ovl5(s32, s32, s32, Point *, u32 *, s32, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801409D4_ovl5 */
s32 func_801409D4_ovl5();
#endif
extern u8 D_8014C14C[];
extern s32 D_8015031C;
extern s32 D_80150400;
extern s32 D_8016DA2C;

void func_80113C3C_ovl5(Scene *arg0) {
    Arg a;
    u8 buf[0x20];
    Point line[2];
    u32 color[2] = { 0x7F3FFF3F, 0x7F3FFF3F };
    s32 id;
    s32 n;

    if (D_8015031C == 0) {
        D_80150400 = arg0->unk2B2;
        id = 6;
        arg0->unk4BC->unk2F0 = func_80114568_ovl5(D_80150400);
    } else {
        D_80150400 = arg0->unk2B0;
        id = 7;
    }
    func_8011D1A4_ovl5(0, 50, 320, 137);
    func_801409D4_ovl5(1, id, 0x10, 2, 0, 1);
    a.n = 5;
    a.x = 45.0f;
    a.y = 120.0f;
#ifdef TARGET_PC
    /* PC: func_801409D4_ovl5 takes its two values as pointer-wide integers (port_decls.h), so
     * the addresses pass whole. */
    func_801409D4_ovl5(1, id, 0xB, (intptr_t)&a, 0, 0);
#else
    func_801409D4_ovl5(1, id, 0xB, &a, 0, 0);
#endif
    a.x = 125.0f;
#ifdef TARGET_PC
    /* PC: as above. */
    func_801409D4_ovl5(1, id, 0xB, (intptr_t)&a, 0, 2);
#else
    func_801409D4_ovl5(1, id, 0xB, &a, 0, 2);
#endif
    func_8013AB54_ovl5(1, 0x1C, 45, 147, 10, 12, "Min.", 5, -1, -1);
    func_801390A8_ovl5(1, 0x1E, 125, 148, 90, 10, 0x4A12, 0x4A11, 0x1C, -1, 0);
    func_801409D4_ovl5(1, 0x1E, 0, 0x80, 0x64, 0);
    if (D_8015031C == 0) {
        func_8013AB54_ovl5(1, 0x20, 125, 147, 10, 12, func_8011B38C_ovl5(0, buf), 5, 0x1C, -1);
    } else {
        func_8013AB54_ovl5(1, 0x20, 125, 147, 10, 12, func_8011B46C_ovl5(0, buf), 5, 0x1C, -1);
    }
    func_801409D4_ovl5(1, 0x20, 0xA, -100, 0, 0);
    func_8013AB54_ovl5(1, 0x1D, 45, 93, 10, 12, "Max.", 5, -1, 0x1C);
    func_801390A8_ovl5(1, 0x1F, 125, 94, 90, 10, 0x4A12, 0x4A11, 0x1D, -1, 0);
    func_801409D4_ovl5(1, 0x1F, 0xA, 100, 0, 0);
    if (D_8015031C == 0) {
        func_8013AB54_ovl5(1, 0x21, 125, 93, 10, 12, func_8011B38C_ovl5(35, buf), 5, 0x1D, -1);
    } else {
        func_8013AB54_ovl5(1, 0x21, 125, 93, 10, 12, func_8011B46C_ovl5(499, buf), 5, 0x1D, -1);
    }
    func_801409D4_ovl5(1, 0x21, 0xA, -100, 0, 0);
    if (D_8015031C == 0) {
        line[0].x = 190;
        line[0].y = 59;
        line[1].x = 300;
        line[1].y = 59;
        func_8013C4B4_ovl5(1, 0x22, 2, line, color, 1, -1, -1);
        func_8013AB54_ovl5(1, 0x23, 280, 56, 9, 9, "Max. 7' 11\"", 5, 0x22, -1);
        line[0].x = 190;
        line[0].y = 74;
        line[1].x = 300;
        line[1].y = 74;
        func_8013C4B4_ovl5(1, 0x24, 2, line, color, 1, -1, 0x22);
        func_8013AB54_ovl5(1, 0x25, 280, 77, 9, 9, "Min. 5' 0\"", 5, 0x24, -1);
    } else {
        func_8013AB54_ovl5(1, 0x22, 270, 90, 8, 12, "Super Heavy", 5, -1, -1);
        func_8013AB54_ovl5(1, 0x23, 270, 105, 8, 12, D_8014C14C, 5, -1, 0x22);
        func_8013AB54_ovl5(1, 0x24, 270, 120, 8, 12, "Light Heavy", 5, -1, 0x22);
        func_801409D4_ovl5(1, 0x22, 0x14, 1, 0, 3);
        if ((D_80150400 >= 0 && D_80150400 < 56) || (D_80150400 >= 56 && D_80150400 < 131) || D_80150400 == 500 ||
            D_80150400 == 503) {
            n = 2;
        } else if ((D_80150400 >= 131 && D_80150400 < 300) || D_80150400 == 501) {
            n = 1;
        } else {
            n = 0;
        }
        func_801409D4_ovl5(1, n + 0x22, 0x14, 0, 0, 0);
    }
    func_801409D4_ovl5(1, 0x22, 0, 0x8005, 0, 3);
    func_801409D4_ovl5(1, 0x1C, 0x10, 10, 0, 3);
    func_801390A8_ovl5(1, 0x28, 125, 106, 32, 8, 0x49B3, 0x49B2, 0x19, -1, 0x1000);
    func_801390A8_ovl5(1, 0x29, 126, 134, 32, 8, 0x49B3, 0x49B2, 0x19, -1, 0x1000);
    func_801409D4_ovl5(1, 0x28, 5, 180, 0, 0);
    func_801409D4_ovl5(1, 0x29, 5, 0, 0, 0);
    func_801409D4_ovl5(1, 0x28, 0x28, 0, 0, 0);
    func_801409D4_ovl5(1, 0x29, 0x28, 0, 0, 0);
    if (D_8015031C == 0) {
        if (D_80150400 == 0) {
            func_801409D4_ovl5(1, 0x29, 7, 0xFF, 0, 0);
        } else {
            func_801409D4_ovl5(1, 0x29, 0x10, 10, 0, 0);
        }
        if (D_80150400 == 39) {
            func_801409D4_ovl5(1, 0x28, 7, 0xFF, 0, 0);
        } else {
            func_801409D4_ovl5(1, 0x28, 0x10, 10, 0, 0);
        }
    } else {
        if (D_80150400 == 0) {
            func_801409D4_ovl5(1, 0x29, 7, 0xFF, 0, 0);
        } else {
            func_801409D4_ovl5(1, 0x29, 0x10, 10, 0, 0);
        }
        if (D_80150400 == 503) {
            func_801409D4_ovl5(1, 0x28, 7, 0xFF, 0, 0);
        } else {
            func_801409D4_ovl5(1, 0x28, 0x10, 10, 0, 0);
        }
    }
#ifdef TARGET_PC
    /* PC: as above. */
    func_801409D4_ovl5(0, 0xA, 0xB, (intptr_t)&a, 0, 0);
#else
    func_801409D4_ovl5(0, 0xA, 0xB, &a, 0, 0);
#endif
    arg0->unk4BC->unk254 = 60.0f;
    arg0->unk4BC->unk258 = 90.0f;
    arg0->unk4BC->unk25C = -750.0f;
    arg0->unk4BC->unk260 = 0x8E3;
    arg0->unk4C4 = 4;
    *arg0->unk4C0 = -15;
    D_8016DA2C = 10;
}
