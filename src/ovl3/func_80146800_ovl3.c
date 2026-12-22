#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 4 uses 0x80150DF0 for a variable of its own; overlay 3's is D_80150DF0_ovl3. */
#define D_80150DF0 D_80150DF0_ovl3
#endif

#ifndef TARGET_PC /* on PC, a command is port.h's Gfx */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u16 flag;
    s16 s;
    s16 t;
    u8 c[4];
} Vtx;

typedef struct {
    s32 x;
    s32 y;
} Pos;

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    u8 unk10; /* 0 .. 3 */
    u8 unk11;
    u8 unk12;
    u8 unk13; /* 1 = another entry follows */
} Ent;

extern s32 D_80150DF0[];
extern s32 D_80150E70[];
extern s32 D_80150EF0[];
extern s32 D_80150F70[];
extern Pos *D_80151070[];

/* color, base and kind are not set when unk10 > 3; arg5 and arg7 are unused */
void func_80146800_ovl3(Gfx **arg0, Vtx **arg1, Ent *arg2, Pos (*arg3)[8], Pos (*arg4)[8], s32 arg5, s32 arg6, void *arg7) {
    Gfx *g = *arg0;
    Vtx *v = *arg1;
    Pos *pos;
    Pos *base;
    s32 *color;
    s32 kind;
    s32 side;
    s32 i;
    s32 j;
    s32 k;
    s32 m;

    i = 0;
    do {
        switch (arg2[i].unk10) {
            case 0:
            case 1:
                kind = 0;
                if (arg2[i].unk12 != 0 && (arg6 & 1)) {
                    color = D_80150EF0;
                } else {
                    color = D_80150DF0;
                }
                base = arg3[arg2[i].unk11];
                break;
            case 2:
            case 3:
                kind = 1;
                if (arg2[i].unk12 != 0 && (arg6 & 1)) {
                    color = D_80150F70;
                } else {
                    color = D_80150E70;
                }
                base = arg4[arg2[i].unk11];
                break;
        }
        pos = D_80151070[arg2[i].unk10];
        for (j = 0; j < 2; j++) {
            side = kind & 1;
            for (k = 0; k < 4; k++) {
                for (m = 0; m < 4; m++) {
                    v[k].c[m] = *color++;
                }
                if (side) {
                    if (k & 2) {
                        v[k].x = pos->x + base->x + arg2[i].unk8;
                        v[k].y = pos->y + base->y + arg2[i].unkC;
                    } else {
                        v[k].x = pos->x + base->x + arg2[i].unk0;
                        v[k].y = pos->y + base->y + arg2[i].unk4;
                    }
                } else {
                    if (k & 1) {
                        v[k].x = pos->x + base->x + arg2[i].unk8;
                        v[k].y = pos->y + base->y + arg2[i].unkC;
                    } else {
                        v[k].x = pos->x + base->x + arg2[i].unk0;
                        v[k].y = pos->y + base->y + arg2[i].unk4;
                    }
                }
                v[k].z = 0;
                pos++;
                base++;
            }
#ifdef TARGET_PC
            /* PC: the vertices' address goes into the command whole (port.h). */
            port_dl_write_addr(g++, 0x01004008, v); /* VTX: load the 4 vertices at v into slots 0 to 3 */
#else
            GW(g++, 0x01004008, (u32)v - 0x80000000);
#endif
            GW(g++, 0xFC51FEA3, 0x44FE773B);
            GW(g++, 0x07000206, 0x604);
            v += 4;
        }
    } while (arg2[i++].unk13 == 1);
    *arg0 = g;
    *arg1 = v;
}
