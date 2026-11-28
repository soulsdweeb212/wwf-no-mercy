#include "common.h"

void func_80009958(s32, s32, s32 *, s32);
void func_80009C94(s32, s32, s32);
void func_80003C94(s32 *, s32, void *, s32);
extern u8 D_80069662;
extern u16 D_80045980[];
extern u8 D_80065E60[];

void func_80009934(s32 a0, u16 a1, s32 a2) {
    s32 sp10[0x100];
    func_80009958(a0, a1, sp10, a2);
}

s32 func_80009654(s32 a0, s32 a1) {
    s32 n = a0 / 10;
    s32 m = 1;
    while (n > 0) {
        m *= 10;
        n /= 10;
    }
    if ((a1 & 0x8C0) == 0x80 && m == 1) {
        m = 10;
    }
    return m;
}

void func_80009DD0(s32 a0, s32 a1, s32 a2) {
    s32 i;
    switch (a2) {
    case 0x20:
        func_80009C94(a0, a1, D_80069662);
    case 0x30:
        func_80009C94(a0, a1, D_80069662);
        break;
    case 0x10:
        for (i = 6; i > 0; i--) {
            func_80009C94(a0, a1, i & 0xFF);
        }
        break;
    }
}

void func_8000A470(s32 a0) {
    s32 sp10[2];
    if (a0 < 0) a0 = 0;
    func_80003C94(sp10, D_80045980[a0 % 10], D_80065E60, 0);
}
