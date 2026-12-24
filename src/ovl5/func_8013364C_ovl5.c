#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 3 uses 0x801507E0 for a variable of its own; overlay 5's is D_801507E0_ovl5. */
#define D_801507E0 D_801507E0_ovl5
#endif

#ifdef TARGET_PC
/* PC: a page row of the scene is port_decls.h's Ovl5Page. */
typedef Ovl5Page Entry;
#else
typedef struct Entry {
    struct Entry *unk0;
    s32 unk4;
} Entry;
#endif
#ifdef TARGET_PC
/* PC: the fields of the scene (port_decls.h's Ovl5Scene) that this file uses, where Ovl5Scene has them:
 * its page rows and pointers are larger on the PC. */
typedef struct {
    char pad0[0x18];   /* N64 +0x000 */
    Entry *unk18;      /* N64 +0x018 */
    Entry *unk1C;      /* N64 +0x01C: the page shown before (an s32 in the N64 view) */
    char pad20[0xA0];  /* N64 +0x020 */
    Entry unk70;       /* N64 +0x070 */
    char pad78[0x618]; /* N64 +0x078 */
    s32 unk4C4;        /* N64 +0x4C4 */
} Scene;
_Static_assert(offsetof(Scene, unk18) == OVL5_SCENE_PC_OFFSET(0x18) &&
                   offsetof(Scene, unk1C) == OVL5_SCENE_PC_OFFSET(0x1C) &&
                   offsetof(Scene, unk70) == OVL5_SCENE_PC_OFFSET(0x70) &&
                   offsetof(Scene, unk4C4) == OVL5_SCENE_PC_OFFSET(0x4C4),
               "Scene follows Ovl5Scene");
#else
typedef struct Scene {
    char pad0[0x18];
    Entry *unk18;
    s32 unk1C;
    char pad20[0x50];
    Entry unk70;
    char pad78[0x44C];
    s32 unk4C4;
} Scene;
#endif

extern s32 D_801507E0;

void func_8010783C_ovl5(u8);
s32 func_80138EF8_ovl5(void);
void func_8013A690_ovl5(s32, s32, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801409D4_ovl5 */
s32 func_801409D4_ovl5(s32, s32, s32, s32, s32, s32);
#endif

void func_8013364C_ovl5(Scene *scene) {
    scene->unk4C4 = 0x80;
    if (func_80138EF8_ovl5() & 0xFF) {
        func_8010783C_ovl5(0);
        func_8013A690_ovl5(0, 0, 0x4995, 0x4994);
        func_801409D4_ovl5(0, 0, 0x10, 0xA, 0x64, 0);
        func_801409D4_ovl5(0, 0, 0, 0, 0, 0);
        func_801409D4_ovl5(0, 8, 0, 0, -0x64, 1);
        func_801409D4_ovl5(0, 0x37, 0, 0x8000, -0x64, 0);
        func_801409D4_ovl5(0, 4, 0, 0, -0x64, 0);
        func_801409D4_ovl5(0, 5, 0, 0x8000, -0x64, 0);
        func_801409D4_ovl5(0, 6, 0, 0x8000, -0x64, 0);
        func_801409D4_ovl5(0, 7, 0, 0x8000, -0x64, 0);
        scene->unk18 = &scene->unk70;
        if (scene->unk18 != NULL) {
            scene->unk18->unk4 = scene->unk1C;
        }
        D_801507E0 = 0;
    }
}
