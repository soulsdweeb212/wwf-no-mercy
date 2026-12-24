#include "common.h"

#ifdef TARGET_PC
/* PC: a page row of the scene is port_decls.h's Ovl5Page. */
typedef Ovl5Page Entry;
#else
typedef struct { s32 unk0; } Entry;
#endif

#ifdef TARGET_PC
/* PC: the fields of the scene (port_decls.h's Ovl5Scene) that this file uses, where Ovl5Scene has them:
 * its page rows and pointers are larger on the PC. */
typedef struct {
    s32 unk0;           /* N64 +0x000 */
    char pad4[0x14];    /* N64 +0x004 */
    Entry *unk18;       /* N64 +0x018 */
    char pad1C[0x468];  /* N64 +0x01C */
    s16 unk250;         /* N64 +0x250 */
    char pad252[0x276]; /* N64 +0x252 */
    s32 *unk4C0;        /* N64 +0x4C0 */
    s32 unk4C4;         /* N64 +0x4C4 */
    char pad4C8[0x7FE]; /* N64 +0x4C8 */
    u8 unkCC6;          /* N64 +0xCC6 */
} Scene;
_Static_assert(offsetof(Scene, unk18) == OVL5_SCENE_PC_OFFSET(0x18) &&
                   offsetof(Scene, unk250) == OVL5_SCENE_PC_OFFSET(0x250) &&
                   offsetof(Scene, unk4C0) == OVL5_SCENE_PC_OFFSET(0x4C0) &&
                   offsetof(Scene, unk4C4) == OVL5_SCENE_PC_OFFSET(0x4C4) &&
                   offsetof(Scene, unkCC6) == OVL5_SCENE_PC_OFFSET(0xCC6),
               "Scene follows Ovl5Scene");
#else
typedef struct {
    s32 unk0;
    char pad4[0x14];
    Entry *unk18;
    char pad1C[0x234];
    s16 unk250;
    char pad252[0x26E];
    s32 *unk4C0;
    s32 unk4C4;
    char pad4C8[0x7FE];
    u8 unkCC6;
} Scene;
#endif

typedef struct { s32 n; f32 x; f32 y; f32 unkC; f32 unk10; } Arg;

void func_80138FF4_ovl5(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80138FE8_ovl5, func_801390A8_ovl5 and func_801409D4_ovl5 */
void func_80138FE8_ovl5(s32);
void func_801390A8_ovl5(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
s32 func_801409D4_ovl5();
#endif
extern s32 D_80150310;
extern s32 D_80150314;
extern s32 D_80150318;
extern s32 D_8016DA2C;
extern u8 D_8016D9E0;

/* Sets page 0 up. */
void func_801085BC_ovl5(Scene *arg0) {
    Arg a;

    func_80138FF4_ovl5();
    D_80150310 = 0;
    D_80150314 = 2;
    D_80150318 = 3;
    a.n = 10;
    a.x = 0.0f;
    a.y = 44.0f;
#ifdef TARGET_PC
    /* PC: func_801409D4_ovl5 takes its two values as pointer-wide integers (port_decls.h), so
     * the addresses pass whole. */
    func_801409D4_ovl5(0, 4, 0xB, (intptr_t)&a, 0, 0);
#else
    func_801409D4_ovl5(0, 4, 0xB, &a, 0, 0);
#endif
    a.y = 42.0f;
#ifdef TARGET_PC
    /* PC: as above. */
    func_801409D4_ovl5(0, 5, 0xB, (intptr_t)&a, 0, 0);
#else
    func_801409D4_ovl5(0, 5, 0xB, &a, 0, 0);
#endif
    a.y = 242.0f;
#ifdef TARGET_PC
    /* PC: as above. */
    func_801409D4_ovl5(0, 6, 0xB, (intptr_t)&a, 0, 0);
#else
    func_801409D4_ovl5(0, 6, 0xB, &a, 0, 0);
#endif
    a.x = 140.0f;
    a.y = 42.0f;
#ifdef TARGET_PC
    /* PC: as above. */
    func_801409D4_ovl5(0, 7, 0xB, (intptr_t)&a, 0, 0);
#else
    func_801409D4_ovl5(0, 7, 0xB, &a, 0, 0);
#endif
    a.x = 140.0f;
    a.y = 200.0f;
#ifdef TARGET_PC
    /* PC: as above. */
    func_801409D4_ovl5(0, 4, 0xE, (intptr_t)&a, 0, 0);
#else
    func_801409D4_ovl5(0, 4, 0xE, &a, 0, 0);
#endif
    a.x = 140.0f;
    a.y = 1.0f;
#ifdef TARGET_PC
    /* PC: as above. */
    func_801409D4_ovl5(0, 5, 0xE, (intptr_t)&a, 0, 0);
    func_801409D4_ovl5(0, 6, 0xE, (intptr_t)&a, 0, 0);
#else
    func_801409D4_ovl5(0, 5, 0xE, &a, 0, 0);
    func_801409D4_ovl5(0, 6, 0xE, &a, 0, 0);
#endif
    a.x = 1.0f;
    a.y = 200.0f;
#ifdef TARGET_PC
    /* PC: as above. */
    func_801409D4_ovl5(0, 7, 0xE, (intptr_t)&a, 0, 0);
#else
    func_801409D4_ovl5(0, 7, 0xE, &a, 0, 0);
#endif
    func_801390A8_ovl5(1, 0, 80, 70, 0x60, 0x18, 0x4A36, 0x4A35, -1, -1, 0);
    func_801390A8_ovl5(1, 1, 80, 90, 0x30, 0x18, 0x4A2A, 0x4A29, -1, 0, 0);
    func_801390A8_ovl5(1, 2, 80, 110, 0x30, 0x18, 0x4A04, 0x4A03, -1, 0, 0);
    func_801409D4_ovl5(1, D_80150310, 0x10, 10, 0, 3);
    func_801409D4_ovl5(1, D_80150310, 0x17, 0, 0, 3);
    func_801409D4_ovl5(1, D_80150310 + arg0->unk18->unk0, 0x17, 1, 0, 0);
    func_801409D4_ovl5(1, D_80150310, 0, 5, -100, 3);
    a.n = 2;
    a.x = 80.0f;
    a.y = arg0->unk18->unk0 * 20.0f + 70.0f;
    func_801390A8_ovl5(0, 10, 80, a.y, 0x80, 0x20, 0x4A02, 0x4A01, -1, -1, 1);
    func_801409D4_ovl5(0, 10, 9, 0xFF00FF00, 0, 0);
    func_801409D4_ovl5(0, 10, 0x1A, 0, 0, 0);
    func_801409D4_ovl5(0, 10, 0, 5, 100, 0);
    if (func_801409D4_ovl5(0, 0x38, 0x16, 0, 0, 0) != 0) {
        func_801409D4_ovl5(0, 0x38, 0xF, 5, 0, 0);
    }
    arg0->unk4C4 = 0x80;
    arg0->unk250 = 0x12;
    func_801409D4_ovl5(0, 0, 0x13, 10, 0, 0);
    func_801409D4_ovl5(0, 0, 0, 0, 100, 0);
    arg0->unk0 = 0;
    D_8016DA2C = 10;
    arg0->unkCC6 = 0;
    D_8016D9E0 = 0;
    func_80138FE8_ovl5(0xF);
}
