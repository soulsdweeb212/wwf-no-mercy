#include "common.h"

#ifdef TARGET_PC
/* PC: the record is port.h's ModelPart, and its triangle list holds port.h's 16-byte Gfx. A command word is cast to
 * u32; the command with the vertices' address is written with port.h's port_dl_write_addr. */
#define GW(g, a, b) { Gfx *_g = (g)++; _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

void func_800DC1B4(ModelPart *);

void func_800DC260(ModelPart *part, u16 mode) {
    Gfx *g;

    func_8000C4FC(part);
    part->loaded = 1;
    part->vtxCount = 4;
    part->triCount = 2;
    func_8000C314(part, part->vtxCount, 0x18, 0x18);
    g = part->tri;
    if (mode != 0) {
        if (mode == 2) {
            GW(g, 0xE3001001, 0xC000);
        } else {
            GW(g, 0xE3001201, 0);
        }
    }
    GW(g, 0xD9DFFFFF, 0);
    port_dl_write_addr(g++, 0x01004008, part->vtx); /* VTX: the part's four vertices, into slots 0 to 3 */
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
    func_800DC1B4(part);
}
#else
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

void func_8000C314(Quad *, s16, s16, s16);
void func_8000C4FC(Quad *);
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
#endif
