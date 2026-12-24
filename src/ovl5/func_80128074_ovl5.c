#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 4 uses 0x801506A0 for a variable of its own; overlay 5's is D_801506A0_ovl5. */
#define D_801506A0 D_801506A0_ovl5
#endif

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
    char pad0[0xE];    /* N64 +0x000 */
    u16 unkE;          /* N64 +0x00E */
    char pad10[0x6];   /* N64 +0x010 */
    u16 unk16;         /* N64 +0x016 */
    State *unk18;      /* N64 +0x018 */
    char pad1C[0x50E]; /* N64 +0x01C */
    s16 unk2F6[1];     /* N64 +0x2F6 */
} Scene;
_Static_assert(offsetof(Scene, unk18) == OVL5_SCENE_PC_OFFSET(0x18) &&
                   offsetof(Scene, unk2F6) == OVL5_SCENE_PC_OFFSET(0x2F6),
               "Scene follows Ovl5Scene");
#else
typedef struct {
    char pad0[0xE];
    u16 unkE;
    char pad10[6];
    u16 unk16;
    State *unk18;
    char pad1C[0x2DA];
    s16 unk2F6[1];
} Scene;
#endif
typedef struct {
    u8 unk0;
    s16 unk2, unk4, unk6, unk8, unkA;
    u8 name[0x44];
} Rec;

void func_800030F4(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80108548_ovl5 (group A's section) */
void func_80108548_ovl5(s32, s32);
#endif
s32 func_80126FFC_ovl5(s32, s32, s32);
void func_801272A4_ovl5(Rec *, s32, s16 *);
void func_8012743C_ovl5(Rec *, s32, u8);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012865C_ovl5 */
s32 func_8012865C_ovl5(s32);
#endif
void func_8012878C_ovl5(Scene *, s32, Rec *);
void func_8012ADBC_ovl5(Scene *);
s32 func_801458A0_ovl5(s32);
extern s32 D_801479E0;
extern s32 D_80150660;
extern s32 D_80150664;
extern s32 D_80150668;
extern s16 D_801506A0[5];
extern s32 D_8016DA28;

void func_80128074_ovl5(Scene *arg0) {
    Rec rec;
    s32 old;

    func_8012ADBC_ovl5(arg0);
    old = func_801458A0_ovl5(6);
    if (arg0->unk16 & 0x800) {
        func_800030F4();
        func_801458A0_ovl5(0);
    } else if (arg0->unk16 & 0x400) {
        func_800030F4();
        func_801458A0_ovl5(1);
    } else if (arg0->unk16 & 8) {
        func_801458A0_ovl5(2);
    } else if (arg0->unk16 & 4) {
        func_801458A0_ovl5(3);
    }
    if (old != func_801458A0_ovl5(6)) {
        func_801272A4_ovl5(&rec, func_8012865C_ovl5(func_801458A0_ovl5(6)), D_801506A0);
        func_8012743C_ovl5(&rec, 3, 0);
        D_80150660 = 10;
    }
    if (D_801479E0 != func_801458A0_ovl5(6) && D_80150660 <= 0) {
        func_801272A4_ovl5(&rec, func_8012865C_ovl5(func_801458A0_ovl5(6)), D_801506A0);
        func_8012878C_ovl5(arg0, func_80126FFC_ovl5(D_8016DA28, D_80150664, D_80150668), &rec);
        D_801479E0 = func_801458A0_ovl5(6);
    }
    if (D_80150660 > 0) {
        D_80150660--;
    }
    if (arg0->unkE & 0x8000) {
        func_80108548_ovl5(0x402, 0x80);
        arg0->unk2F6[func_80126FFC_ovl5(D_8016DA28, D_80150664, D_80150668)] = func_8012865C_ovl5(func_801458A0_ovl5(6));
        D_801479E0 = -1;
        arg0->unk18 = arg0->unk18->unk4;
    } else if (arg0->unkE & 0x4000) {
        func_80108548_ovl5(0x403, 0x80);
        D_801479E0 = -1;
        arg0->unk18 = arg0->unk18->unk4;
    }
}
