#include "common.h"

typedef struct {
    u8 pad0[0x4C0];
    s32 *unk4C0;
} Scene;

u8 *func_801084CC_ovl5(s16 id);
extern s32 D_801056DC;

void func_8013086C_ovl5(Scene *arg0, u8 *parts, s32 i) {
    u8 *p = func_801084CC_ovl5(0x4AAC) + 8;

    p += i * 12;

    if (*p != 0) {
        parts[0x3] = *p;
    }
    p++;
    if (*p != 0) {
        parts[0x6] = *p;
    }
    p++;
    if (*p != 0) {
        parts[0x9] = *p;
        *arg0->unk4C0 = -0x18;
        D_801056DC = 1;
    }
    p++;
    if (*p != 0) {
        parts[0x0] = *p;
    }
    p++;
    if (*p != 0) {
        parts[0x33] = *p;
    }
    p++;
    if (*p != 0) {
        parts[0xF] = *p;
    }
    p++;
    if (*p != 0) {
        parts[0x1B] = *p;
    }
    p++;
    if (*p != 0) {
        parts[0x1E] = *p;
    }
    p++;
    if (*p != 0) {
        parts[0x27] = *p;
    }
    p++;
    if (*p != 0) {
        parts[0x2A] = *p;
        parts[0x2D] = *p;
    }
    p++;
    if (*p != 0) {
        parts[0x30] = *p;
    }
    p++;
    if (*p != 0) {
        parts[0x39] = *p;
        *arg0->unk4C0 = -0x19;
        D_801056DC = 2;
    }
}
