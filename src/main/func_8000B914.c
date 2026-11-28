#include "common.h"

s32 func_800015B4(s32, s32, s32, s32, f32);
s32 func_8000C4FC();
s32 func_800007D4();
s32 func_80003C94();
s32 func_8000AE78();
s32 bzero();
s32 func_80007F94();
extern u16 *D_80047EA4;
extern u8 *D_80047124[];

void func_8000C548(s32 a0, s32 a1, s8 a2, s32 a3, s32 a4, f32 a5) {
    func_800015B4(a0, a2, a3, a4, a5);
    func_8000C4FC(a1);
}

void func_8000C314(s32 *p, s16 a1, s16 a2, s16 a3) {
    s32 t = a1 << 4;
    s32 v = func_800007D4(t + ((a2 / 2) + (a3 + 5)) * 8);
    p[4] = v;
    p[5] = v;
    v += t;
    p[6] = v;
    p[7] = v + a3 * 8;
}

void func_8000B914(s32 a0, s32 a1) {
    u8 sp10[16];
    u8 sp20[16];
    s32 s2;
    u8 *s0;
    bzero(a1, 0xD8);
    bzero(a1, 0xB8);
    s2 = a1 + 0xB8;
    bzero(s2, 0x20);
    if (a0 != 0) {
        s0 = D_80047124[func_8000AE78(a0) * 4];
        func_80003C94(sp10, *(u16 *)(s0 + 0xA), a1);
        func_80003C94(sp20, *(u16 *)(s0 + 0xC), s2);
    }
}

void func_8000B780(s32 a0, s32 a1) {
    u16 *tbl = D_80047EA4;
    u16 *e;
    s32 p;
    bzero(a0, 0x15);
    e = tbl + a1;
    func_80007F94(a0, (s32)D_80047EA4 + e[0]);
    p = a0 + 0x15;
    bzero(p, 0xB);
    func_80007F94(p, (s32)D_80047EA4 + e[1]);
    p = a0 + 0x20;
    bzero(p, 0x11);
    func_80007F94(p, (s32)D_80047EA4 + e[2]);
}
