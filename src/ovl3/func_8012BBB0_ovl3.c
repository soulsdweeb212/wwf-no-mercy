#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#ifdef TARGET_PC
/* PC: Range is port_decls.h's MenuRange, which the functions declared there take. */
typedef MenuRange Range;
#else
typedef struct {
    s32 min;
    s32 max;
} Range;
#endif

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u16 flag;
} Pos;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u16 flag;
    s16 s;
    s16 t;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} Vtx;

typedef struct {
    s8 unk0;
    s16 unk2[4];
    u8 unkA[4];
    u8 unkE;
    u8 padF[0xF];
    u8 unk1E;
    u8 pad1F[3];
} Team;

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

extern u8 D_8014E4A8[];
extern u8 D_8014E4B0[];
extern u8 D_8014E4C0[];
extern u8 D_8014E4CC[];
extern u8 D_8014E4D8[];
extern u8 D_8014E4E8[];
extern u8 D_8014E4F8[];
extern Vtx *D_80158328;

s8 func_8000AB9C(s32, s32);
u32 func_80034AE0(void *);
#ifdef TARGET_PC
/* PC: port_decls.h declares func_800DD740_ovl1, func_800DF3BC_ovl1, func_8011D5C8_ovl3 and func_8011D894_ovl3. */
void func_8011C004_ovl3(Vtx *, Range *, Range *, s32, s32, s32, s32);
#else
u8 *func_800DD740_ovl1(s32);
s32 func_800DF3BC_ovl1(s32, s32);
void func_8011C004_ovl3(Vtx *, Range *, Range *, s32, s32, s32, s32);
void func_8011D5C8_ovl3(Gfx **, u8 *, s32, Range *, Range *, s32, s32);
s32 func_8011D894_ovl3(Gfx **, Vtx *, s32, s32 *, s32 *, s32, u8, s32);
#endif
void func_80122D88_ovl3(Gfx **, s32, Range *, Range *);

/* func_8012BBB0_ovl3 - name: drawMatchPictures(gfx, box, match, alpha)
 *
 * Draws a match's pictures (inferred): by the kind of match +0xE, its wrestlers' small pictures (func_8000AB9C +
 * 0x45B3) in the cells of the kind's table, the winner marked by the result +0x1E, and for some kinds the belt or
 * picture 0x4855 or 0x4857.
 */
void func_8012BBB0_ovl3(Gfx **arg0, Pos *arg1, Team *arg2, s32 arg3) {
    Range x;
    Range y;
    Gfx *g;
    s32 w;
    s32 h;
    s32 n;
    s32 p1;
    s32 x1;
    s32 y1;
    s32 p2;
    s32 x2;
    s32 y2;
    u8 kind;
    u8 *tab;
    s32 first;
    s32 flags;
    s32 pal;
    s32 id;
    s32 i;
    s32 j;

    g = *arg0;
    kind = arg2->unk1E;
    if (kind != 0) {
        switch (arg2->unkE) {
        case 0:
        case 5:
        case 6:
        case 13:
            if (kind == 3) {
                p1 = -1;
                p2 = -1;
                x1 = -1;
                y1 = -1;
                x2 = -1;
                y2 = -1;
            } else if (kind == 1) {
                p1 = 0;
                p2 = 1;
                x1 = 0x24;
                y1 = 0x24;
                x2 = 0x28;
                y2 = 0x24;
            } else {
                p1 = 1;
                p2 = 0;
                x1 = 0x28;
                y1 = 0x24;
                x2 = 0x24;
                y2 = 0x24;
            }
            break;
        case 10:
            if (kind == 3) {
                p1 = -1;
                p2 = -1;
                x1 = -1;
                y1 = -1;
                x2 = -1;
                y2 = -1;
            } else if (kind == 1) {
                p1 = 0;
                p2 = 1;
                x1 = 0x24;
                y1 = 0x26;
                x2 = 0x28;
                y2 = 0x26;
            } else {
                p1 = 1;
                p2 = 0;
                x1 = 0x28;
                y1 = 0x26;
                x2 = 0x24;
                y2 = 0x26;
            }
            break;
        case 3:
        case 8:
        case 15:
            if (kind == 0xF) {
                p1 = -1;
                p2 = -1;
                x1 = -1;
                y1 = -1;
                x2 = -1;
                y2 = -1;
            } else {
                switch (kind & 3) {
                case 1:
                    p1 = 0;
                    x1 = 0x22;
                    y1 = 0x24;
                    break;
                case 2:
                    p1 = 1;
                    x1 = 0x26;
                    y1 = 0x24;
                    break;
                case 3:
                    p1 = 2;
                    x1 = 0x2A;
                    y1 = 0x24;
                    break;
                }
                switch (kind & 0xC) {
                case 4:
                    p2 = 0;
                    x2 = 0x22;
                    y2 = 0x24;
                    break;
                case 8:
                    p2 = 1;
                    x2 = 0x26;
                    y2 = 0x24;
                    break;
                case 0xC:
                    p2 = 2;
                    x2 = 0x2A;
                    y2 = 0x24;
                    break;
                }
            }
            break;
        case 11:
            if (kind == 0xF) {
                p1 = -1;
                p2 = -1;
                x1 = -1;
                y1 = -1;
                x2 = -1;
                y2 = -1;
            } else {
                switch (kind & 3) {
                case 1:
                    p1 = 0;
                    x1 = 0x22;
                    y1 = 0x26;
                    break;
                case 2:
                    p1 = 1;
                    x1 = 0x26;
                    y1 = 0x26;
                    break;
                case 3:
                    p1 = 2;
                    x1 = 0x2A;
                    y1 = 0x26;
                    break;
                }
                switch (kind & 0xC) {
                case 4:
                    p2 = 0;
                    x2 = 0x22;
                    y2 = 0x26;
                    break;
                case 8:
                    p2 = 1;
                    x2 = 0x26;
                    y2 = 0x26;
                    break;
                case 0xC:
                    p2 = 2;
                    x2 = 0x2A;
                    y2 = 0x26;
                    break;
                }
            }
            break;
        case 4:
        case 9:
        case 16:
            if (kind == 3) {
                p1 = -1;
                p2 = -1;
                x1 = -1;
                y1 = -1;
                x2 = -1;
                y2 = -1;
            } else if (kind == 1) {
                p1 = 0;
                p2 = 2;
                x1 = 0x24;
                y1 = 0x24;
                x2 = 0x2A;
                y2 = 0x24;
            } else {
                p1 = 2;
                p2 = 0;
                x1 = 0x2A;
                y1 = 0x24;
                x2 = 0x24;
                y2 = 0x24;
            }
            break;
        case 1:
        case 7:
        case 14:
            if (kind == 3) {
                p1 = -1;
                p2 = -1;
                x1 = -1;
                y1 = -1;
                x2 = -1;
                y2 = -1;
            } else if (kind == 1) {
                p1 = 0;
                p2 = 2;
                x1 = 0x24;
                y1 = 0x24;
                x2 = 0x28;
                y2 = 0x24;
            } else {
                p1 = 2;
                p2 = 0;
                x1 = 0x28;
                y1 = 0x24;
                x2 = 0x24;
                y2 = 0x24;
            }
            break;
        case 12:
            if (kind == 3) {
                p1 = -1;
                p2 = -1;
                x1 = -1;
                y1 = -1;
                x2 = -1;
                y2 = -1;
            } else if (kind == 1) {
                p1 = 0;
                p2 = 2;
                x1 = 0x24;
                y1 = 0x24;
                x2 = 0x28;
                y2 = 0x26;
            } else {
                p1 = 2;
                p2 = 0;
                x1 = 0x28;
                y1 = 0x26;
                x2 = 0x24;
                y2 = 0x24;
            }
            break;
        case 2:
            p2 = -1;
            x2 = -1;
            y2 = -1;
            switch (kind) {
            case 1:
                p1 = 0;
                x1 = 0x22;
                y1 = 0x22;
                break;
            case 2:
                p1 = 1;
                x1 = 0x24;
                y1 = 0x26;
                break;
            case 3:
                p1 = 2;
                x1 = 0x28;
                y1 = 0x26;
                break;
            case 4:
                p1 = 3;
                x1 = 0x2A;
                y1 = 0x22;
                break;
            }
            break;
        }
    }
    switch (arg2->unkE) {
    case 2:
        tab = D_8014E4B0;
        n = 4;
        break;
    case 1:
    case 7:
    case 14:
        tab = D_8014E4F8;
        n = 4;
        break;
    case 11:
        tab = D_8014E4D8;
        n = 4;
        break;
    case 12:
        tab = D_8014E4E8;
        n = 4;
        break;
    case 10:
        tab = D_8014E4CC;
        n = 3;
        break;
    case 3:
    case 4:
    case 8:
    case 9:
    case 15:
    case 16:
        tab = D_8014E4C0;
        n = 3;
        break;
    default:
        tab = D_8014E4A8;
        n = 2;
        break;
    }
    for (i = 0; i < n; i++) {
        first = FALSE;
        if (arg2->unkE >= 10 && arg2->unkE <= 12) {
            first = i == 0;
        }
        x.min = arg1[tab[0]].x;
        x.max = arg1[tab[1]].x;
        y.min = arg1[tab[2]].y;
        y.max = arg1[tab[3]].y;
        x.min -= 4;
        x.max += 4;
        y.min -= 4;
        y.max += 4;
        pal = 3; /* a constant in the call is not hoisted out of the loop as in the ROM */
        flags = first ? 6 : 2;
        if (func_8011D894_ovl3(&g, D_80158328, 0x459A, &w, &h, pal, arg3 / 2, flags) != 0) {
#ifdef TARGET_PC
            /* PC: the vertices go into the command by their address (DL_ADDR), where the N64 writes the physical
             * address that func_80034AE0 (osVirtualToPhysical) gives. */
            port_dl_write_addr(g++, 0x01004008, D_80158328); /* VTX: 4 vertices, slots 0 to 3 */
#else
            GW(g++, 0x01004008, func_80034AE0(D_80158328));
#endif
            func_8011C004_ovl3(D_80158328++, &x, &y, 0, 0, w, h);
            D_80158328 += 3;
            GW(g++, 0x07000206, 0x604);
            GW(g++, 0xE7000000, 0);
            GW(g++, 0xE3001001, 0x8000);
        }
        x.min = arg1[tab[0]].x;
        x.max = arg1[tab[1]].x;
        y.min = arg1[tab[2]].y;
        y.max = arg1[tab[3]].y;
        GW(g++, 0xFA000000, arg3 & 0xFF);
        func_800DF3BC_ovl1(0x45B3, 0);
        func_80122D88_ovl3(&g, func_8000AB9C(arg2->unk2[i], arg2->unkA[i] & 3) + 0x45B3, &x, &y);
        if (first) {
            x.min = arg1[32].x;
            y.min = arg1[32].y;
            x.max = arg1[33].x;
            y.max = arg1[33].y;
            if (func_8011D894_ovl3(&g, D_80158328, 0x45B0, &w, &h, 5, arg3, 6) != 0) {
#ifdef TARGET_PC
                /* PC: the vertices' address, as above. */
                port_dl_write_addr(g++, 0x01004008, D_80158328); /* VTX: 4 vertices, slots 0 to 3 */
#else
                GW(g++, 0x01004008, func_80034AE0(D_80158328));
#endif
                func_8011C004_ovl3(D_80158328++, &x, &y, 0, 0, w, h);
                D_80158328 += 3;
                GW(g++, 0x07000206, 0x604);
                GW(g++, 0xE7000000, 0);
                GW(g++, 0xE3001001, 0x8000);
            }
            GW(g++, 0xFA000000, arg3 & 0xFF);
            func_80122D88_ovl3(&g, 0x45AF, &x, &y);
        }
        tab += 4;
    }
    GW(g++, 0xFA000000, arg3 & 0xFF);
    switch (arg2->unkE) {
    case 3:
    case 8:
    case 11:
    case 15:
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 2; j++) {
                if (i != 0) {
                    x.min = arg1[48].x;
                    y.min = arg1[48].y;
                    x.max = arg1[49].x;
                    y.max = arg1[49].y;
                } else {
                    x.min = arg1[46].x;
                    y.min = arg1[46].y;
                    x.max = arg1[47].x;
                    y.max = arg1[47].y;
                }
                id = (j != 0) ? 0x459E : 0x4848;
                func_800DF3BC_ovl1(id, 0);
                func_80122D88_ovl3(&g, id, &x, &y);
            }
        }
        break;
    case 4:
    case 9:
    case 16:
        x.min = arg1[50].x;
        y.min = arg1[50].y;
        x.max = arg1[51].x;
        y.max = arg1[51].y;
        func_800DF3BC_ovl1(0x45AE, 0);
        func_80122D88_ovl3(&g, 0x45AE, &x, &y);
        for (i = 0; i < 2; i++) {
            id = (i != 0) ? 0x459E : 0x4848;
            x.min = arg1[48].x;
            y.min = arg1[48].y;
            x.max = arg1[49].x;
            y.max = arg1[49].y;
            func_800DF3BC_ovl1(id, 0);
            func_80122D88_ovl3(&g, id, &x, &y);
        }
        break;
    default:
        for (i = 0; i < 2; i++) {
            id = (i != 0) ? 0x459E : 0x4848;
            x.min = arg1[44].x;
            y.min = arg1[44].y;
            x.max = arg1[45].x;
            y.max = arg1[45].y;
            func_800DF3BC_ovl1(id, 0);
            func_80122D88_ovl3(&g, id, &x, &y);
        }
        break;
    case 2:
        break;
    }
    if (kind != 0) {
        if (p1 < 0 && p2 < 0) {
            x.min = arg1[10].x;
            y.min = arg1[10].y;
            x.max = arg1[11].x;
            y.max = arg1[11].y;
#ifdef TARGET_PC
            /* PC: the vertices' address, as above. */
            port_dl_write_addr(g++, 0x01004008, D_80158328); /* VTX: 4 vertices, slots 0 to 3 */
#else
            GW(g++, 0x01004008, func_80034AE0(D_80158328));
#endif
            GW(g++, 0xFA000000, (arg3 & 0xFF) | 0x8000);
#ifdef TARGET_PC
            /* PC: the character's text is an address, which the key holds whole (port_decls.h, MenuKey). */
            func_8011D5C8_ovl3(&g, menu_key_text(func_800DD740_ovl1(0xF1B0)), 0x34, &x, &y, 0x8000, 0x50);
#else
            func_8011D5C8_ovl3(&g, func_800DD740_ovl1(0xF1B0), 0x34, &x, &y, 0x8000, 0x50);
#endif
        } else {
            if (p1 >= 0) {
                GW(g++, 0xFA000000, (arg3 & 0xFF) | 0x8000);
                x.min = arg1[x1].x;
                x.max = arg1[x1 + 1].x;
                y.min = arg1[y1].y;
                y.max = arg1[y1 + 1].y;
                func_800DF3BC_ovl1(0x4855, 0);
                func_80122D88_ovl3(&g, 0x4855, &x, &y);
            }
            if (p2 >= 0) {
                GW(g++, 0xFA000000, arg3 & 0xFF);
                x.min = arg1[x2].x;
                x.max = arg1[x2 + 1].x;
                y.min = arg1[y2].y;
                y.max = arg1[y2 + 1].y;
                func_800DF3BC_ovl1(0x4857, 0);
                func_80122D88_ovl3(&g, 0x4857, &x, &y);
            }
        }
    }
    *arg0 = g;
}
