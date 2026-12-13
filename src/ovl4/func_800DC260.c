#include "common.h"

typedef struct {
    u32 w0;
    u32 w1;
} Cmd;

typedef struct {
    s8 unk0;
    s8 unk1;
    s8 unk2;
    u8 pad3[5];
    s16 unk8;
    s16 unkA;
    u8 padC[8];
    void *vtx;
    Cmd *dl2;
    Cmd *dl;
} Quad;

#define GW(g, a, b) { Cmd *_g = (g)++; _g->w0 = (a); _g->w1 = (b); }

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000C314 and func_8000C4FC */
void func_8000C314(Quad *, s16, s16, s16);
void func_8000C4FC(Quad *);
#endif
u32 func_80034AE0(void *);
void func_800DC1B4(Quad *);

void func_800DC260(Quad *arg0, u16 mode) {
    Cmd *g;

    func_8000C4FC(arg0);
    arg0->unk0 = 1;
    arg0->unk2 = 4;
    arg0->unk1 = 2;
    func_8000C314(arg0, arg0->unk2, 0x18, 0x18);
    g = arg0->dl;
    if (mode != 0) {
        if (mode == 2) {
            GW(g, 0xE3001001, 0xC000);
        } else {
            GW(g, 0xE3001201, 0);
        }
    }
    GW(g, 0xD9DFFFFF, 0);
    GW(g, 0x01004008, func_80034AE0(arg0->vtx));
    GW(g, 0x06000204, 0x40206);
    GW(g, 0xE7000000, 0);
    GW(g, 0xD9FFFFFF, 0x200000);
    if (mode != 0) {
        if (mode == 2) {
            GW(g, 0xE3001001, 0x8000);
        } else {
            GW(g, 0xE3001201, 0x2000);
        }
    }
    GW(g, 0xDF000000, 0);
    func_800DC1B4(arg0);
}
