#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 3 uses 0x801507E0 for a variable of its own; overlay 5's is D_801507E0_ovl5. */
#define D_801507E0 D_801507E0_ovl5
#endif

typedef struct Entry {
    struct Entry *unk0;
    s32 unk4;
} Entry;
typedef struct Scene {
    char pad0[0x18];
    Entry *unk18;
    s32 unk1C;
    char pad20[0x50];
    Entry unk70;
    char pad78[0x44C];
    s32 unk4C4;
} Scene;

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
