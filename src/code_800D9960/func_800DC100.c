#include "common.h"

s32 func_80007F94(s32, s32);
s32 func_8000A888(s16, s32);
s16 func_80013F8C(s16);
extern s32 D_800A8958[];

void func_800DBA28(s32 arg0, s16 arg1) {
    func_80007F94(arg0, func_8000A888(func_80013F8C(arg1), D_800A8958[arg1]));
}

s32 func_80009F6C(s32, s32);
void func_8000A1BC(s32, s16);
s32 func_8000A830(s16, s16, s16);
extern s16 D_80153194;
extern s32 D_8015319C;
extern s16 D_801531A0;
extern s16 D_801531A2;

void func_800DB8AC(s16 arg0, s16 arg1) {
    if (D_801531A0 != arg0) {
        D_80153194 = -1;
        D_801531A2 = 0;
        if (D_8015319C != 0) {
            D_801531A0 = 0x1000;
            func_8000A1BC(D_8015319C, arg0);
            D_8015319C = 0;
            return;
        }
        D_801531A0 = arg0;
        D_8015319C = func_80009F6C(func_8000A830(arg0, arg1, arg0), 0x30);
        return;
    }
    if (D_801531A0 >= 0) {
        D_801531A2 = 1;
    }
}

typedef struct { u32 flags; u8 pad[0x20]; f32 f24; } In;
typedef struct { u8 pad[0x14]; In *in; } Ob;
void func_800015B4(Ob *, s32, f32, f32, f32);
void func_80002268(Ob *);
void func_8000FA54(Ob *, s32, f32, f32);

void func_800DC100(Ob *o, u32 n) {
    func_800015B4(o, 5, 0.0f, 0.0f, 0.0f);
    func_8000FA54(o, 0, (f32)n, 0.0f);
    func_80002268(o);
    o->in->flags |= 0x80;
    o->in->f24 = -3000.0f;
}
