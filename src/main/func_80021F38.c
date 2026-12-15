#include "common.h"

typedef struct Obj {
    s32 f0; u8 pad[0x8]; f32 fC; f32 f10; u8 pad2[0x18]; s16 f2C; s16 f2E; s32 f30;
} Obj;
typedef struct Ent {
    u8 pad0[0xC];
    u8 *f0C;
    u8 *f10;
    Obj *f14;
    u8 pad[0xDC - 0x18];
} Ent;
extern Ent D_80084000[];
extern Obj *D_80084370[][10];
s32 func_800007D4(s32);
void func_8000161C(void *);
void func_80001684(void *, s32);
void func_80021980(void *, s16);
void func_80021B10(void *, s32);
void func_80021D64(void *);
/* func_80021F38 - name: makeRingSideRopes(side, colours)
 *
 * Builds the three ropes of one ring side (D_80084000[side]). A side has 7 joints, at x = -224 + 74 * i, and 6 rope
 * pieces between them; each piece is drawn as a mesh of its own (made by func_80001684, put on the draw list by
 * func_8000161C).
 *   - 84 vertices (7 joints x 3 ropes x 4; 0x540 bytes) and one triangle list shared by all pieces (0xC0 bytes,
 *     func_80021D64). A vertex is one corner point of a triangle: position, texture position, colour.
 *   - 6 work blocks (the game's per-mesh records), saved in D_80084370[side]: piece i uses 24 vertices from joint i
 *     on, has its centre at x = -187 + 74 * i (the middle of its two joints), y = 200 (+0x0C, +0x10), and has key 1,
 *     which makes it draw with the F3DLX.Rej microcode (func_80002FA4, func_80002DE4).
 *   - Then fills the vertices: func_80021980 (colours, texture, place along the side), func_80021B10 (bulges). */
void func_80021F38(s32 arg0, s16 arg1) {
    Ent *e = &D_80084000[arg0];
    Obj *o;
    Obj **row;
    s32 i;
    e->f0C = (u8 *)func_800007D4(0x540);
    e->f10 = (u8 *)func_800007D4(0xC0);
    func_80021D64(e->f10);
    row = D_80084370[arg0];
    for (i = 0; i < 6; i++) {
        e->f14 = 0;
        func_80001684(e, 0);
        func_8000161C(e);
        o = e->f14;
        o->f0 = 1;
        o->f2C = 0x18;
        o->f2E = 0;
        o->f30 = (s32)(e->f0C + i * 0xC0);
        o->fC = -0xBB + i * 0x4A;
        o->f10 = 200.0f;
        row[i] = o;
    }
    func_80021980(e, arg1);
    func_80021B10(e->f0C, arg0);
}
