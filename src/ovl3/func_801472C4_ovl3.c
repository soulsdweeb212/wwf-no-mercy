#include "common.h"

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

#ifdef TARGET_PC
/* PC: the bracket's paths and their steps are port_decls.h's MenuBracketPath and MenuBracketStep, with the fields of
 * this file's views. */
typedef MenuBracketStep Pair;
typedef MenuBracketPath Count;
#else
typedef struct {
    s32 unk0;
    s32 unk4;
} Pair;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    Pair *unkC;
} Count;
#endif

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Node;

extern s32 D_80150EF0[];
extern s32 D_80150F70[];
extern Pos *D_80151070[];

/* draws the bracket line of the current match while it grows (0.03125 = 1 / 32); arg4 and arg16 are unused, i and side stay unset when
   the player has no line left, n for other values of arg10 */
void func_801472C4_ovl3(Gfx **arg0, Vtx **arg1, s32 arg2, s32 arg3, s32 arg4, Ent *arg5, Ent *arg6, Count *arg7, Count *arg8, Node *arg9, s32 arg10, s32 arg11, Pos (*arg12)[8], Pos (*arg13)[8], Pos (*arg14)[8], Pos (*arg15)[8], void *arg16, s32 arg17) {
    Gfx *g = *arg0;
    Vtx *v = *arg1;
    Ent *e;
    Pos *pos;
    Pos *base;
    s32 *color;
    s32 n;
    s32 i;
    u8 side;
    s32 done;
    s32 j;
    s32 k;
    s32 m;
    u8 kind;
    f32 d;

    if (arg10 == 1) {
        n = arg9[arg11].unk0;
    }
    if (arg10 == 2) {
        n = arg9[arg11].unk4;
    }
    if (arg9[arg11].unkC != -1) {
        if (arg9[arg11].unk10 == 0) {
            arg9[arg9[arg11].unkC].unk0 = n;
        } else {
            arg9[arg9[arg11].unkC].unk4 = n;
        }
    }
    arg9[arg11].unk8 = n;
    done = 0;
    e = arg5;
    if (arg3 >= arg2) {
        if (arg7[n].unk0 != arg7[n].unk8) {
            if (arg17 < 0x20) {
                i = arg7[n].unkC[arg7[n].unk0].unk0;
            } else {
                i = arg7[n].unkC[arg7[n].unk0].unk4;
            }
            e = arg5;
            side = 0;
        }
    } else if (arg9[arg11].unkC == -1) {
        done = 1;
    } else if (n < arg3) {
        if (arg7[n].unk0 < arg7[n].unk8) {
            if (arg17 < 0x20) {
                i = arg7[n].unkC[arg7[n].unk0].unk0;
            } else {
                i = arg7[n].unkC[arg7[n].unk0].unk4;
            }
            e = arg5;
            side = 0;
        }
    } else {
        n -= arg3;
        e = arg6;
        if (arg8[n].unk4 < arg8[n].unk8) {
            if (arg17 < 0x20) {
                i = arg8[n].unkC[arg8[n].unk4].unk0;
            } else {
                i = arg8[n].unkC[arg8[n].unk4].unk4;
            }
            side = 1;
        }
    }
    if (!done) {
        switch (e[i].unk10) {
            case 0:
            case 1:
                color = D_80150EF0;
                if (side == 0) {
                    base = arg12[e[i].unk11];
                } else {
                    base = arg14[e[i].unk11];
                }
                break;
            case 2:
            case 3:
                color = D_80150F70;
                if (side == 0) {
                    base = arg13[e[i].unk11];
                } else {
                    base = arg15[e[i].unk11];
                }
                break;
        }
        kind = e[i].unk10;
        pos = D_80151070[kind];
        for (j = 0; j < 2; j++) {
            for (k = 0; k < 4; k++) {
                for (m = 0; m < 4; m++) {
                    v[k].c[m] = *color++;
                }
                if (kind == 0) {
                    if (k & 1) {
                        d = (e[i].unk8 - e[i].unk0) * ((arg17 - 0x20) * 0.03125f);
                        v[k].x = pos->x + base->x + e[i].unk0 + d;
                        v[k].y = pos->y + base->y + e[i].unkC;
                    } else {
                        v[k].x = pos->x + base->x + e[i].unk0;
                        v[k].y = pos->y + base->y + e[i].unk4;
                    }
                }
                if (kind == 1) {
                    if (k & 1) {
                        v[k].x = pos->x + base->x + e[i].unk8;
                        v[k].y = pos->y + base->y + e[i].unkC;
                    } else {
                        v[k].x = pos->x + base->x + e[i].unk8 - (e[i].unk8 - e[i].unk0) * ((arg17 - 0x20) * 0.03125f);
                        v[k].y = pos->y + base->y + e[i].unk4;
                    }
                }
                if (kind == 2) {
                    if (k & 2) {
                        v[k].x = pos->x + base->x + e[i].unk8;
                        d = (e[i].unkC - e[i].unk4) * (arg17 * 0.03125f);
                        v[k].y = pos->y + base->y + e[i].unk4 + d;
                    } else {
                        v[k].x = pos->x + base->x + e[i].unk0;
                        v[k].y = pos->y + base->y + e[i].unk4;
                    }
                }
                if (kind == 3) {
                    if (k & 2) {
                        v[k].x = pos->x + base->x + e[i].unk8;
                        v[k].y = pos->y + base->y + e[i].unkC;
                    } else {
                        v[k].x = pos->x + base->x + e[i].unk0;
                        v[k].y = pos->y + base->y + e[i].unkC - (e[i].unkC - e[i].unk4) * (arg17 * 0.03125f);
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
    }
    *arg0 = g;
    *arg1 = v;
}
