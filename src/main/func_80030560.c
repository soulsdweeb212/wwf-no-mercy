#include "common.h"

typedef struct { u8 pad0[2]; s8 f2; s32 f4; s32 f8; s32 fC; s32 f10; } S560;
s32 func_8002EDA0(void *, void *, s32);
s32 func_80036CD0(s32, s32, s32);
s32 func_8003D530(void *, s32, s32);
s32 func_8003D590(void *, s32, void *);
s32 func_8003D640(s32);
extern s32 D_800A8448;
extern s32 D_800A8454;

void func_80030560(S560 *a, s32 b, u32 c, s32 d, u32 len, s32 e) {
    s32 sp10;
    u32 t;
    func_8003D530(&D_800A8448, D_800A8454 | 0x10000, 0xF0000000);
    func_8003D590(&D_800A8448, D_800A8454, &sp10);
    a->f2 = b;
    a->f4 = e;
    a->f8 = d;
    if ((((c + len) - 1) & 0xF00) != (c & 0xF00)) {
        t = 0x100 - (c & 0xFF);
        len -= t;
        a->f10 = t << 7;
        a->fC = func_8003D640(c);
        func_8002EDA0(&D_800A8448, a, 0);
        func_80036CD0(e, 0, 1);
        c = (c + 0x100) & 0xF00;
        a->f8 = a->f8 + a->f10;
    }
    while (len > 0x100) {
        len -= 0x100;
        a->f10 = 0x8000;
        a->fC = func_8003D640(c);
        func_8002EDA0(&D_800A8448, a, 0);
        func_80036CD0(e, 0, 1);
        a->f8 = a->f8 + a->f10;
        c += 0x100;
    }
    a->f10 = len << 7;
    a->fC = func_8003D640(c);
    func_8002EDA0(&D_800A8448, a, 0);
}
