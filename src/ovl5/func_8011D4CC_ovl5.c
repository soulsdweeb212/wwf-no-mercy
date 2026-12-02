#include "common.h"

typedef struct Entry {
    char pad0[4];
    struct Entry *unk4;
} Entry;
typedef struct Scene {
    char pad0[0x18];
    Entry *unk18;
} Scene;

void func_8010783C_ovl5(u8);
s32 func_80138EF8_ovl5(void);
s32 func_801409D4_ovl5(s32, s32, s32, s32, s32, s32);

void func_8011D4CC_ovl5(Scene *scene, s8 *arg1) {
    if (func_80138EF8_ovl5() & 0xFF) {
        func_8010783C_ovl5(0);
        func_801409D4_ovl5(0, 0, 0x10, 0xA, 0, 0);
        func_801409D4_ovl5(0, 0, 0, 0, 0x64, 0);
        func_801409D4_ovl5(0, 8, 0, 0, -0x64, 1);
        func_801409D4_ovl5(0, 0x37, 0, 0x8000, -0x64, 0);
        func_801409D4_ovl5(0, 0x38, 0, 0x8000, -0x64, 0);
        func_801409D4_ovl5(0, 4, 0, 0, 0, 0);
        func_801409D4_ovl5(0, 5, 0, 0, -0x64, 0);
        func_801409D4_ovl5(0, 6, 0, 0, -0x64, 0);
        func_801409D4_ovl5(0, 7, 0, 0, -0x64, 0);
        *arg1 = 0;
        scene->unk18 = scene->unk18->unk4;
    }
}
