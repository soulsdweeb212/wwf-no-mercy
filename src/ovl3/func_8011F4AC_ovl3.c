#include "common.h"

typedef struct {
    u32 w0;
    u32 w1;
} Gfx;

typedef struct {
    s32 min;
    s32 max;
} Range;

typedef struct {
    s16 x, y, z;
    u16 flag;
} Pos;

typedef struct {
    s32 unk0;
    Pos *unk4;
} Sub;

typedef struct {
    u8 pad0[0x56];
    u8 unk56;
    u8 pad57[0x11];
    Sub *unk68;
} Obj;

typedef struct {
    s16 unk0;
    char name[0x36];
} Stable;

typedef struct Tex Tex;

extern Stable D_800A99B4[];
s32 func_801091F0_ovl3(void);
void func_8000A3B8(Gfx **);
Tex *func_800DD6C4_ovl1(s32, s32);
Tex *func_800DF3BC_ovl1(char *, s32);
void func_8011BD60_ovl3(Gfx *, s32, s32);
s32 func_8011CD58_ovl3(Tex *, Range *, s32);
void func_8011CE80_ovl3(Gfx **, Tex *, Range *, Range *, s32, s32);

void func_8011F4AC_ovl3(Gfx **arg0, Obj *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    Range x;
    Range y;
    Gfx *g;
    Pos *pos;
    Tex *tex;

    g = *arg0;
    pos = arg1->unk68->unk4;
    if (func_801091F0_ovl3() == 0xC) {
        if (!(arg3 & 1)) {
            tex = func_800DD6C4_ovl1(0xF1C9, 0x8230);
        } else {
            tex = func_800DD6C4_ovl1(0xF1CA, 0x8230);
        }
    } else {
        tex = func_800DF3BC_ovl1(D_800A99B4[arg3].name, 0x8230);
    }
    if (tex != NULL) {
        x.min = pos[4].x + arg4;
        y.min = pos[4].y + arg5;
        x.max = pos[5].x + arg4;
        y.max = pos[5].y + arg5;
        func_8000A3B8(&g);
        func_8011BD60_ovl3(g++, 0, arg1->unk56);
        func_8011CE80_ovl3(&g, tex, &x, &y, 4, func_8011CD58_ovl3(tex, &x, 0xA0));
    }
    *arg0 = g;
}
