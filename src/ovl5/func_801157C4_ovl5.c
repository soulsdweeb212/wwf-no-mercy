#include "common.h"

#ifdef TARGET_PC
/* PC: a page row of the scene is port_decls.h's Ovl5Page. */
typedef Ovl5Page State;
#else
typedef struct {
    char pad0[4];
    void *unk4;
} State;
#endif

#ifdef TARGET_PC
/* PC: the fields of the scene (port_decls.h's Ovl5Scene) that this file uses, where Ovl5Scene has them:
 * its page rows and pointers are larger on the PC. */
typedef struct {
    char pad0[0xE];     /* N64 +0x000 */
    u16 unkE;           /* N64 +0x00E */
    char pad10[0x6];    /* N64 +0x010 */
    u16 unk16;          /* N64 +0x016 */
    State *unk18;       /* N64 +0x018 */
    char pad1C[0x468];  /* N64 +0x01C */
    s16 unk250;         /* N64 +0x250 */
    char pad252[0x61];  /* N64 +0x252 */
    u8 unk2B3;          /* N64 +0x2B3 */
    u8 unk2B4;          /* N64 +0x2B4 */
    char pad2B5[0x233]; /* N64 +0x2B5 */
    s32 unk4DC;         /* N64 +0x4DC */
    s16 unk4E0[1];      /* N64 +0x4E0 */
} Scene;
_Static_assert(offsetof(Scene, unk18) == OVL5_SCENE_PC_OFFSET(0x18) &&
                   offsetof(Scene, unk250) == OVL5_SCENE_PC_OFFSET(0x250) &&
                   offsetof(Scene, unk2B3) == OVL5_SCENE_PC_OFFSET(0x2B3) &&
                   offsetof(Scene, unk2B4) == OVL5_SCENE_PC_OFFSET(0x2B4) &&
                   offsetof(Scene, unk4DC) == OVL5_SCENE_PC_OFFSET(0x4DC) &&
                   offsetof(Scene, unk4E0) == OVL5_SCENE_PC_OFFSET(0x4E0),
               "Scene follows Ovl5Scene");
#else
typedef struct {
    char pad0[0xE];
    u16 unkE;
    char pad10[6];
    u16 unk16;
    State *unk18;
    char pad1C[0x234];
    s16 unk250;
    char pad252[0x61];
    u8 unk2B3;
    u8 unk2B4;
    char pad2B5[0x227];
    s32 unk4DC;
    s16 unk4E0[1];
} Scene;
#endif

u8 *func_8011B518_ovl5(s32, u8 *, s32, s16 *);
u8 *func_8011B63C_ovl5(s32, u8 *, s32, s16 *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80108548_ovl5 and func_8011E488_ovl5 */
void func_80108548_ovl5(s32, s32);
void func_8011E488_ovl5(s32);
#endif
s32 func_801458A0_ovl5(s32);
extern u8 D_801477CC;
extern s32 D_8015031C;

void func_801157C4_ovl5(Scene *arg0) {
    u8 name[0x20];

    if (D_801477CC != 0) {
        if (D_8015031C == 2) {
            func_8011B518_ovl5(func_801458A0_ovl5(6), name, arg0->unk4DC, arg0->unk4E0);
            arg0->unk250 = name[0] + 0x16;
            func_8011E488_ovl5(arg0->unk2B4);
        } else {
            arg0->unk250 = arg0->unk2B3 + 0x16;
            func_8011B63C_ovl5(func_801458A0_ovl5(6), name, arg0->unk4DC, arg0->unk4E0);
            func_8011E488_ovl5(name[0]);
        }
        if (arg0->unkE & 0xC000) {
            arg0->unk250 = 0x14;
            func_8011E488_ovl5(-1);
            D_801477CC = 0;
        }
    } else {
        if (arg0->unk16 & 0x800) {
            func_801458A0_ovl5(0);
        }
        if (arg0->unk16 & 0x400) {
            func_801458A0_ovl5(1);
        }
        if (arg0->unk16 & 8) {
            func_801458A0_ovl5(2);
        }
        if (arg0->unk16 & 4) {
            func_801458A0_ovl5(3);
        }
        if (arg0->unkE & 2) {
            D_801477CC = 1;
        }
        if (arg0->unkE & 0x8000) {
            func_80108548_ovl5(0x402, 0x80);
            if (D_8015031C == 2) {
                func_8011B518_ovl5(func_801458A0_ovl5(6), name, arg0->unk4DC, arg0->unk4E0);
                arg0->unk2B3 = name[0];
            } else {
                func_8011B63C_ovl5(func_801458A0_ovl5(6), name, arg0->unk4DC, arg0->unk4E0);
                arg0->unk2B4 = name[0];
            }
            arg0->unk250 = 0x14;
            arg0->unk18 = arg0->unk18->unk4;
        } else if (arg0->unkE & 0x4000) {
            func_80108548_ovl5(0x403, 0x80);
            arg0->unk250 = 0x14;
            arg0->unk18 = arg0->unk18->unk4;
        }
    }
}
