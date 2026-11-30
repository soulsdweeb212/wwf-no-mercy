#include "common.h"

typedef struct {
    s8 pad0[0x4DC];
    s32 unk4DC;
    s8 unk4E0[1];
} Work;

s32 func_80036AD0(char *, char *, ...);
s32 func_800D9AB0_ovl1(s32, s16, s16);
void func_8011BBD0_ovl5(s32, s32, s32, u8, u8 *, s32, s8 *);
void func_801390A8_ovl5(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_8013AB54_ovl5(s32, s32, s32, s32, s32, s32, char *, s32, s32, s32);
extern char D_8014BDC4[];
extern s32 D_8015031C;
extern s32 D_80150414;
extern s32 D_80150418;
extern u8 D_8015041F;

s32 func_8011C328_ovl5(s32 arg0, s32 arg1, Work *arg2) {
    u8 sp30[0x20];
    char buf[0x20];

    func_8011BBD0_ovl5(D_80150414, D_80150418, arg1, D_8015041F, sp30, arg2->unk4DC, arg2->unk4E0);
    func_80036AD0(buf, D_8014BDC4, &sp30[2]);
    func_801390A8_ovl5(2, arg0, 0, 0, 0x50, 0xE, 0x4A12, 0x4A11, -1, -1, 0);
    func_8013AB54_ovl5(2, arg0 + 6, 0, 0, 0xA, 0xE, buf, 5, arg0, -1);
    return (func_800D9AB0_ovl1(4, D_8015031C - 4, sp30[0]) & 0xFF) == 1;
}
