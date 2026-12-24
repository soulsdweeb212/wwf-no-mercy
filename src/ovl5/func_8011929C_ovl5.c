#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 3 uses 0x8015045C for a variable of its own; overlay 5's is D_8015045C_ovl5. */
#define D_8015045C D_8015045C_ovl5
#endif

#ifdef TARGET_PC
/* PC: a page row of the scene is port_decls.h's Ovl5Page. */
typedef Ovl5Page List;
#else
typedef struct List {
    s32 unk0;
    struct List *unk4;
} List;
#endif

#ifdef TARGET_PC
/* PC: the fields of the scene (port_decls.h's Ovl5Scene) that this file uses, where Ovl5Scene has them:
 * its page rows and pointers are larger on the PC. */
typedef struct {
    char pad0[0x18];   /* N64 +0x000 */
    List *unk18;       /* N64 +0x018 */
    char pad1C[0x6E0]; /* N64 +0x01C */
    s32 *unk4C0;       /* N64 +0x4C0 */
    s32 unk4C4;        /* N64 +0x4C4 */
} Scene;
_Static_assert(offsetof(Scene, unk18) == OVL5_SCENE_PC_OFFSET(0x18) &&
                   offsetof(Scene, unk4C0) == OVL5_SCENE_PC_OFFSET(0x4C0) &&
                   offsetof(Scene, unk4C4) == OVL5_SCENE_PC_OFFSET(0x4C4),
               "Scene follows Ovl5Scene");
#else
typedef struct {
    char pad0[0x18];
    List *unk18;
    char pad1C[0x4A4];
    s32 *unk4C0;
    s32 unk4C4;
} Scene;
#endif

typedef struct { s32 n; f32 x; f32 y; f32 unkC; f32 unk10; } Arg;
typedef struct { s16 unk0; char name[0x36]; } Ent;

void func_80138FF4_ovl5(void);
void func_8011D1A4_ovl5(s32, s32, s32, s32);
void func_80124148_ovl5(Scene *, s8 *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8013B0D8_ovl5 */
void func_8013B0D8_ovl5(s32, s32, s32, s32, s32, s32, char *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
#endif
void func_801390A8_ovl5(s32, s32, s32, s32, s32, s32, s16, s16, s32, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801409D4_ovl5 */
s32 func_801409D4_ovl5(s32, s32, s32, s32, s32, s32);
#endif
#ifdef TARGET_PC
/* PC: D_800A99B4 is the count (+0x24) of D_800A9990's row 0 (port_decls.h's Stable), and the N64 code reaches the rows'
 * names (+0x26) through it; the PC reaches them through the rows (pc_rules 3.8). */
extern Stable D_800A9990[12];
#else
extern Ent D_800A99B4[];
#endif
extern s8 D_8015045C[12];
extern s32 D_80150310;
extern s32 D_80150314;
extern s32 D_80150318;
extern s32 D_8016DA2C;

void func_8011929C_ovl5(Scene *arg0) {
    Arg a;
    s32 i;
    s32 x;
    s32 y;

    func_80138FF4_ovl5();
    func_8011D1A4_ovl5(0, 60, 320, 140);
    func_80124148_ovl5(arg0, D_8015045C);
    for (i = 0; i < 12; i++) {
        if (D_8015045C[i] < 0) {
            break;
        }
        x = i % 2 * 120 + 100;
        y = i / 2 * 20 + 80;
        if (i == 0) {
#ifdef TARGET_PC
            /* PC: the row's name, as above. */
            func_8013B0D8_ovl5(1, 0, x, y, 8, 10, (u8 *)D_800A9990[D_8015045C[0]].name, 5, 0, 0,
                               100, 12, 0x4A10, 0x4A0F, -1, -1);
#else
            func_8013B0D8_ovl5(1, 0, x, y, 8, 10, D_800A99B4[D_8015045C[0]].name, 5, 0, 0,
                               100, 12, 0x4A10, 0x4A0F, -1, -1);
#endif
        } else {
#ifdef TARGET_PC
            /* PC: as above. */
            func_8013B0D8_ovl5(1, i, x, y, 8, 10, (u8 *)D_800A9990[D_8015045C[i]].name, 5, 0, 0,
                               100, 12, 0x4A10, 0x4A0F, -1, 0);
#else
            func_8013B0D8_ovl5(1, i, x, y, 8, 10, D_800A99B4[D_8015045C[i]].name, 5, 0, 0,
                               100, 12, 0x4A10, 0x4A0F, -1, 0);
#endif
        }
    }
    D_80150310 = 0;
    D_80150314 = i - 1;
    D_80150318 = i;
    if (arg0->unk18->unk0 >= i) {
        arg0->unk18->unk0 = i - 1;
    }
    func_801409D4_ovl5(1, 0, 0x10, 10, 0, 3);
    func_801409D4_ovl5(1, D_80150310, 0x17, 0, 0, 3);
    func_801409D4_ovl5(1, D_80150310 + arg0->unk18->unk0, 0x17, 1, 0, 0);
    a.n = 2;
    a.x = arg0->unk18->unk0 % 2 * 120 + 100;
    a.y = arg0->unk18->unk0 / 2 * 20 + 80;
    func_801390A8_ovl5(0, 10, a.x, a.y, 148, 32, 0x4A02, 0x4A01, -1, -1, 1);
    func_801409D4_ovl5(0, 10, 9, 0xFF00FF00, 0, 0);
    func_801409D4_ovl5(0, 10, 0x1A, 0, 0, 0);
    func_801409D4_ovl5(0, 10, 0, 5, 100, 0);
    arg0->unk4C4 = 0x80;
    *arg0->unk4C0 = -0x12;
    D_8016DA2C = 10;
}
