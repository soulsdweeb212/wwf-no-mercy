#include "common.h"

typedef struct Scene {
    s32 unk0;
    char pad4[0x4B8];
    s32 unk4BC;
    char pad4C0[4];
    s32 unk4C4;
    s32 unk4C8;
} Scene;

extern s32 D_801507E0;
extern s32 D_801507E4;

void func_8001A4A4(s32, s32, u8 *, s32);
s32 func_80135E4C_ovl5(Scene *, u8 *, u8, s32);
void func_80138FE8_ovl5(s8);
s32 func_801409D4_ovl5(s32, s32, s32, s32, s32, s32);

void func_80132F9C_ovl5(Scene *scene) {
    s32 i;

    func_801409D4_ovl5(0, 0, 0x12, 5, 0, 0);
    func_801409D4_ovl5(0, 8, 0, 0x80, 0, 1);
    func_801409D4_ovl5(0, 0x37, 0, 0x80, 0, 0);
    func_801409D4_ovl5(0, 0x38, 0, 0x80, 0, 0);
    func_801409D4_ovl5(0, 0xA, 0, 0x80, 0x64, 0);
    func_801409D4_ovl5(0, 4, 0, 0x80, 0, 0);
    func_801409D4_ovl5(0, 5, 0, 0x80, 0, 0);
    func_801409D4_ovl5(0, 6, 0, 0x80, 0, 0);
    func_801409D4_ovl5(0, 7, 0, 0x80, 0, 0);
    if (scene->unk0 == 7) {
        func_801409D4_ovl5(1, 0, 0xF, 5, 0, 0);
        func_801409D4_ovl5(1, 1, 0xF, 5, 0, 0);
        func_801409D4_ovl5(1, 2, 0xF, 5, 0, 0);
        for (i = 0; i < 0x24; i++) {
            func_801409D4_ovl5(1, i + 3, 0xF, 5, 0, 0);
        }
        func_801409D4_ovl5(1, 0x27, 0xF, 5, 0, 3);
        func_801409D4_ovl5(1, 0x2C, 0xF, 5, 0, 3);
        func_801409D4_ovl5(1, 0x2F, 0x12, 5, 0, 0);
        func_801409D4_ovl5(1, 0x31, 0x12, 5, 0, 0);
        func_801409D4_ovl5(1, 0x30, 0x12, 5, 0, 0);
        func_801409D4_ovl5(1, 0x32, 0x12, 5, 0, 0);
        func_801409D4_ovl5(1, 0x36, 0x12, 5, 0, 0);
    } else {
        func_80135E4C_ovl5(scene, 0, 0xFF, 0);
        func_8001A4A4(-1, 0, scene->unk4BC + 0x5C7, 3);
        D_801507E4 = 0;
        func_80138FE8_ovl5(1);
    }
    scene->unk4C4 = 0x80;
    scene->unk4C8 = 0x80;
    D_801507E0 = 4;
}
