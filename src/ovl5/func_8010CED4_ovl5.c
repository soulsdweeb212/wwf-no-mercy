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
    s32 unk0;           /* N64 +0x000 */
    char pad4[0x14];    /* N64 +0x004 */
    Node *unk18;        /* N64 +0x018 */
    char pad1C[0x6E0];  /* N64 +0x01C */
    s32 *unk4C0;        /* N64 +0x4C0 */
    char pad4C4[0x802]; /* N64 +0x4C4 */
    u8 unkCC6;          /* N64 +0xCC6 */
} Scene;
_Static_assert(offsetof(Scene, unk18) == OVL5_SCENE_PC_OFFSET(0x18) &&
                   offsetof(Scene, unk4C0) == OVL5_SCENE_PC_OFFSET(0x4C0) &&
                   offsetof(Scene, unkCC6) == OVL5_SCENE_PC_OFFSET(0xCC6),
               "Scene follows Ovl5Scene");
#else
typedef struct {
    s32 unk0;
    char pad4[0x14];
    Node *unk18;
    char pad1C[0x4A4];
    s32 *unk4C0;
    char pad4C4[0x802];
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

void func_80015364(s32);
void func_8001E7A4(s32);
void func_8010CD78_ovl5(s32, Scene *);
void func_8011D1A4_ovl5(s32, s32, s32, s32);
void func_8012D408_ovl5(s32, s32, s32, Scene *);
void func_80138FF4_ovl5(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801390A8_ovl5, func_8013B0D8_ovl5 and func_801409D4_ovl5 */
void func_801390A8_ovl5(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_8013B0D8_ovl5(s32, s32, s32, s32, s32, s32, u8 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
s32 func_801409D4_ovl5(s32, s32, s32, s32, s32, s32);
#endif
void func_801469D0_ovl5(s32);
void func_80146B30_ovl5(s32);
extern s32 D_80150310;
extern s32 D_80150314;
extern s32 D_80150318;
extern u8 D_8016D9D8;
extern s32 D_8016DA2C;

void func_8010CED4_ovl5(Scene *arg0) {
    Arg pos;
    s32 i;

    func_80138FF4_ovl5();
    D_80150314 = 9;
    D_80150310 = 0;
    D_80150318 = 10;
    func_8010CD78_ovl5(0, arg0);
    func_8011D1A4_ovl5(0, 0x50, 0x140, 0x7F);
    if (func_801409D4_ovl5(0, 0x2F, 0x16, 0, 0, 0) != 0) {
        func_801409D4_ovl5(0, 0x2F, 0xF, 5, 0, 0);
        func_801409D4_ovl5(0, 0x4C, 0xF, 5, 0, 0);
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
    if (func_801409D4_ovl5(0, 0x36, 0x16, 0, 0, 0) != 0) {
        func_801409D4_ovl5(0, 0x36, 0xF, 5, 0, 0);
        func_801409D4_ovl5(0, 0x35, 0xF, 5, 0, 0);
    }
    func_8013B0D8_ovl5(1, 0, 0x5A, 0x5A, 0xC, 0xA, "Grappling", 5, 0, 1, 0x5F, 4, 0x4A10, 0x4A0F, -1, -1);
    func_8013B0D8_ovl5(1, 1, 0x5A, 0x64, 0xC, 0xA, "Standing", 5, 0, 1, 0x5F, 4, 0x4A10, 0x4A0F, -1, 0);
    func_8013B0D8_ovl5(1, 2, 0x5A, 0x6E, 0xC, 0xA, "Running", 5, 0, 1, 0x5F, 4, 0x4A10, 0x4A0F, -1, 0);
    func_8013B0D8_ovl5(1, 3, 0x5A, 0x78, 0xC, 0xA, "Ground", 5, 0, 1, 0x5F, 4, 0x4A10, 0x4A0F, -1, 0);
    func_8013B0D8_ovl5(1, 4, 0x5A, 0x82, 0xC, 0xA, "Turnbuckle", 5, 0, 1, 0x5F, 4, 0x4A10, 0x4A0F, -1, 0);
    func_8013B0D8_ovl5(1, 5, 0x5A, 0x8C, 0xC, 0xA, "Ringside", 5, 0, 1, 0x5F, 4, 0x4A10, 0x4A0F, -1, 0);
    func_8013B0D8_ovl5(1, 6, 0x5A, 0x96, 0xC, 0xA, "Apron", 5, 0, 1, 0x5F, 4, 0x4A10, 0x4A0F, -1, 0);
    func_8013B0D8_ovl5(1, 7, 0x5A, 0xA0, 0xC, 0xA, "Irish Whip", 5, 0, 1, 0x5F, 4, 0x4A10, 0x4A0F, -1, 0);
    func_8013B0D8_ovl5(1, 8, 0x5A, 0xAA, 0xC, 0xA, "Taunt", 5, 0, 1, 0x5F, 4, 0x4A10, 0x4A0F, -1, 0);
    func_8013B0D8_ovl5(1, 9, 0x5A, 0xB4, 0xC, 0xA, "Double Team", 5, 0, 1, 0x5F, 4, 0x4A10, 0x4A0F, -1, 0);
    func_801409D4_ovl5(1, D_80150310, 0x10, 0xA, 0, 3);
    for (i = 0; i < 6; i++) {
        if (i == 2) {
            func_801409D4_ovl5(0, i + 0x17, 8, 0xFF404040, 0, 0);
            func_801409D4_ovl5(0, i + 0x1D, 8, 0xFFA0A0A0, 0, 0);
        } else {
            func_801409D4_ovl5(0, i + 0x17, 8, 0xFFA0A0A0, 0, 0);
            func_801409D4_ovl5(0, i + 0x1D, 8, 0xFF404040, 0, 0);
        }
    }
    func_801409D4_ovl5(0, 0x23, 0x19, 0, 0, 3);
    func_801409D4_ovl5(0, 0x25, 0x19, 1, 0, 0);
    pos.n = 2;
    pos.x = 90.0f;
    pos.y = arg0->unk18->cursor * 10.0f + 91.0f;
    func_801390A8_ovl5(0, 0xA, pos.x, pos.y, 0x64, 0x1E, 0x4A02, 0x4A01, -1, -1, 1);
    func_801409D4_ovl5(0, 0xA, 9, 0xFF00FF00, 0, 0);
    func_801409D4_ovl5(0, 0xA, 0x1A, 0, 0, 0);
    func_801409D4_ovl5(0, 0xA, 0, 5, 0x64, 0);
    func_8012D408_ovl5(arg0->unk18->cursor, 0, 0, arg0);
    D_8016DA2C = 0xA;
    *arg0->unk4C0 = -0x10;
    func_8001E7A4(1);
    func_801469D0_ovl5(1);
    func_80146B30_ovl5(0);
    D_8016D9D8 = arg0->unkCC6 < 2;
    if (D_8016D9D8 != 0) {
        func_801409D4_ovl5(0, 0x4A, 0x13, 0xA, 0, 0);
    } else {
        func_801409D4_ovl5(0, 0x4A, 0x12, 5, 0, 0);
    }
    for (i = 0; i < 4; i++) {
        func_80015364(i);
    }
}
