#include "common.h"

#ifdef TARGET_PC
/* PC: a page row of the scene is port_decls.h's Ovl5Page. */
typedef Ovl5Page Entry;
#else
typedef struct Entry {
    s32 unk0;
    struct Entry *unk4;
    s32 unk8[3];
} Entry; /* 0x14 bytes */
#endif

#ifdef TARGET_PC
/* PC: the fields of the scene (port_decls.h's Ovl5Scene) that this file uses, where Ovl5Scene has them:
 * its page rows and pointers are larger on the PC. */
typedef struct {
    u8 pad0[0xE];    /* N64 +0x000 */
    u16 unkE;        /* N64 +0x00E */
    u8 pad10[0x6];   /* N64 +0x010 */
    u16 unk16;       /* N64 +0x016 */
    Entry *unk18;    /* N64 +0x018 */
    Entry *unk1C;    /* N64 +0x01C */
    Entry unk20[28]; /* N64 +0x020 */
} Scene;
_Static_assert(offsetof(Scene, unk18) == OVL5_SCENE_PC_OFFSET(0x18) &&
                   offsetof(Scene, unk1C) == OVL5_SCENE_PC_OFFSET(0x1C) &&
                   offsetof(Scene, unk20) == OVL5_SCENE_PC_OFFSET(0x20),
               "Scene follows Ovl5Scene");
#else
typedef struct {
    u8 pad0[0xE];
    u16 unkE;
    u8 pad10[6];
    u16 unk16;
    Entry *unk18;
    Entry *unk1C;
    Entry unk20[28];
} Scene;
#endif

typedef struct { s32 n; f32 x; f32 y; f32 unkC; f32 unk10; } Arg;

#ifdef TARGET_PC
/* PC: the definitions' types of func_801409D4_ovl5 (its two values are pointer-wide integers; group D's section of
 * port_decls.h declares the same) and func_80108548_ovl5 (an s16 and a u32; group A's section). */
s32 func_801409D4_ovl5(s32 layer, s32 n, s32 op, intptr_t value1, intptr_t value2, s32 which);
void func_80108548_ovl5(s16 arg0, u32 arg1);
#else
s32 func_801409D4_ovl5();
void func_80108548_ovl5(s32, s32);
#endif
void func_8011AF2C_ovl5(s32, s32, s32, s32);
void func_8012ADBC_ovl5(Scene *);
void func_8012D408_ovl5(s32, s32, s32, Scene *);
extern s32 D_8016DA28;
extern s32 D_80150664;
extern s32 D_80150674;
extern s32 D_80150678[];
extern s16 D_8009EDD4;

void func_80126178_ovl5(Scene *arg0) {
    Arg a;
    s32 old;
    s32 dir = 0;

    func_8012ADBC_ovl5(arg0);
    old = arg0->unk18->unk0;
    if (arg0->unk16 & 0x400) {
        dir = 2;
        if (++arg0->unk18->unk0 >= D_80150674) {
            arg0->unk18->unk0 = 0;
        }
    }
    if (arg0->unk16 & 0x800) {
        if (--arg0->unk18->unk0 < 0) {
            arg0->unk18->unk0 = D_80150674 - 1;
        }
        dir = 0;
    }
    if (arg0->unk18->unk0 != old) {
        func_80108548_ovl5(0x401, 0x80);
        a.n = 2;
        a.x = 90.0f;
        a.y = arg0->unk18->unk0 * 11.0f + 81.0f;
#ifdef TARGET_PC
        /* PC: func_801409D4_ovl5 takes its two values as pointer-wide integers (group D's section of
         * port_decls.h), so the addresses pass whole. */
        func_801409D4_ovl5(0, 0xA, 0xB, (intptr_t)&a, 0, 0);
#else
        func_801409D4_ovl5(0, 0xA, 0xB, &a, 0, 0);
#endif
        func_8011AF2C_ovl5((s32)a.x, (s32)a.y - 5, 0, dir);
        func_8011AF2C_ovl5((s32)a.x, (s32)a.y + 5, 0, dir);
        func_8011AF2C_ovl5((s32)a.x - 0x28, (s32)a.y, 1, dir);
        func_8011AF2C_ovl5((s32)a.x + 0x28, (s32)a.y, 1, dir);
        func_8012D408_ovl5(D_8016DA28, arg0->unk18->unk0, 0, arg0);
    }
    if (arg0->unkE & 0x8000) {
        func_80108548_ovl5(0x402, 0x80);
        D_80150664 = D_80150678[D_8016DA28] = arg0->unk18->unk0;
        arg0->unk18 = &arg0->unk20[20];
        if (arg0->unk18 != NULL) {
            arg0->unk18->unk4 = arg0->unk1C;
        }
    } else if (arg0->unkE & 0x4000) {
        func_80108548_ovl5(0x403, 0x80);
        D_80150664 = D_80150678[D_8016DA28] = arg0->unk18->unk0;
        D_8009EDD4 = 0;
        arg0->unk18 = arg0->unk18->unk4;
    }
}
