#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

#ifdef TARGET_PC
/* PC: Range is port_decls.h's MenuRange, which the functions declared there take. */
typedef MenuRange Range;
#else
typedef struct {
    s32 min;
    s32 max;
} Range;
#endif

#ifdef TARGET_PC
/* PC: the box's points are MenuPoints; an entry's +0x68 is a row of D_8014BA98, MenuEntryStyle (its box's points at
 * +0x4); the entries are port_decls.h's MenuEntry (0xA0 bytes on the PC: its addresses from N64 +0x64 on take 8). */
typedef MenuPoint Pos;
typedef MenuEntryStyle Sub;
#else
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u16 flag;
} Pos;

typedef struct {
    s32 unk0;
    Pos *unk4;
} Sub;
#endif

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

#ifdef TARGET_PC
/* PC: as above. */
typedef MenuEntry Part;
#else
typedef struct {
    u8 pad0[0x4C];
    s8 unk4C;
    u8 pad4D[9];
    u8 unk56;
    u8 pad57[9];
    u16 unk60;
} Part;
#endif

typedef struct {
    u8 pad0[0x104];
    s32 unk104;
    s16 unk108;
    u8 pad10A[0x286];
    u8 unk390[16];
} Game;

typedef struct {
    u8 unk0[0x18];
} Entrant;

typedef struct {
    u8 pad0[0x42];
    Entrant unk42[1];
} Match;

extern Game D_800A9478;
extern Match D_800A8788;
extern Vtx *D_80158328;

void func_8000A3B8(Gfx **);
u32 func_80034AE0(void *);
void func_800DAC40_ovl1(s32, Range *, Range *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DD740_ovl1, func_800DF3BC_ovl1, func_800E0AF0_ovl1,
                   * func_801091F0_ovl3 and func_8010AD64_ovl3 */
u8 *func_800DD740_ovl1(s32);
s32 func_800DF3BC_ovl1(u8 *, s32);
s32 func_800E0AF0_ovl1(Gfx **, s32, s32, s32);
s32 func_801091F0_ovl3(void);
u8 *func_8010AD64_ovl3(s32);
#endif
s32 func_8010ADF4_ovl3(s32);
void func_8011BD60_ovl3(Gfx *, s32, s32);
void func_8011C004_ovl3(Vtx *, Range *, Range *, s32, s32, s32, s32);
void func_8011CA60_ovl3(Gfx **, Range *, Range *, s32, s32, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8011CD58_ovl3, func_8011CE80_ovl3 and func_8011D894_ovl3 */
s32 func_8011CD58_ovl3(s32, Range *, s32);
void func_8011CE80_ovl3(Gfx **, s32, Range *, Range *, s32, s32);
s32 func_8011D894_ovl3(Gfx **, Vtx *, u16, s32 *, s32 *, s8, u8, s32);
#endif
void func_80122D88_ovl3(Gfx **, s32, Range *, Range *);
void func_80124914_ovl3(s32, Range *, Range *);

/* func_801249AC_ovl3 - name: drawBracketEntrant(gfx, part, box, flags, id, palette, dx, dy, mode)
 *
 * Draws one entrant's box of a tournament screen (inferred): the selection pulse (bit 0x100), picture id over the
 * box, a small picture of overlay 1's resource 0x67 (bit 0x40), and the entrant's name: from D_800A8788 for game
 * mode 0xF, character 0xF15D for mode 0xE, else func_8010AD64_ovl3's (bit 0x400 of the text flags when
 * func_8010ADF4_ovl3 has bit 0x10).
 *
 * Terms:
 *   flags   low 4 bits the entrant, 0x800 nothing but the picture, 0x100 selected, 0x200 and 0x400 highlights.
 *   mode    0: draw all; bit 1: the picture from the box's third row.
 */
void func_801249AC_ovl3(Gfx **arg0, Part *arg1, Pos *arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8) {
    Range x;
    Range y;
    Gfx *g;
    s32 w;
    s32 h;
    s32 n;
    u8 *text;
    s32 kind;
#ifdef TARGET_PC
    /* PC: the drawn text's entry is a TextSlot (an s32 on the N64). */
    TextSlot *tex;
#else
    s32 tex;
#endif
    s32 k;
    s32 bottom;

    g = *arg0;
    x.min = arg2[6].x + arg6;
    x.max = arg2[7].x + arg6;
    y.min = arg2[6].y + arg7;
    y.max = arg2[7].y + arg7;
    func_80124914_ovl3(D_800A9478.unk108, &x, &y);
    if (!(arg3 & 0x800)) {
        if ((arg3 & 0x100) && func_8011D894_ovl3(&g, D_80158328, 0x4583, &w, &h, 10, arg1->unk56, -1) != 0) {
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
            GW(g++, 0xFA000000, arg1->unk56);
        }
    }
    x.min = arg2[0].x + arg6;
    x.max = arg2[3].x + arg6;
    if (arg8 != 0) {
        y.min = arg2[2].y + arg7;
        bottom = arg2[3].y;
    } else {
        y.min = arg2[0].y + arg7;
        bottom = arg2[1].y;
    }
    y.max = bottom + arg7;
    if (arg4 != 0) {
        func_80122D88_ovl3(&g, arg4, &x, &y);
    }
    if (!(arg3 & 0x800)) {
        if (arg3 & 0x400) {
            func_8011BD60_ovl3(g++, 0x40, arg1->unk56);
        }
        n = arg3 & 0xF;
        y.min = arg2[0].y + arg7;
        y.max = arg2[1].y + arg7;
        if (arg3 & 0x40) {
            if (!(arg3 & 0x10) && func_800E0AF0_ovl1(&g, arg1->unk4C * 16, 0x20, 0x67) != 0) {
                if (arg1->unk60 & 0x80) {
                    x.min = arg2[4].x + arg6;
                    x.max = arg2[1].x + arg6;
                } else {
                    x.min = arg2[2].x + arg6;
                    x.max = arg2[5].x + arg6;
                }
                if (arg3 & 0x100) {
                    func_800DAC40_ovl1(D_800A9478.unk108, &x, &y);
                }
                func_8011CA60_ovl3(&g, &x, &y, 0, 0, 0x1F, 0xF);
                y.min = arg2[0].y + arg7;
                y.max = arg2[1].y + arg7;
            }
        }
        x.min = arg2[1].x + arg6;
        x.max = arg2[2].x + arg6;
        if (arg3 & 0x200) {
            func_8011BD60_ovl3(g++, 0x80, arg1->unk56);
        }
        kind = 0x30;
        if (func_801091F0_ovl3() == 0xF) {
            text = D_800A8788.unk42[D_800A9478.unk390[n]].unk0;
        } else if (func_801091F0_ovl3() == 0xE && n >= 10) {
            text = func_800DD740_ovl1(0xF15D);
        } else {
            text = func_8010AD64_ovl3(n);
            if (D_800A9478.unk104 & 2) {
                k = func_8010ADF4_ovl3(n * 2);
            } else {
                k = func_8010ADF4_ovl3(n);
            }
            if (k & 0x10) {
                kind |= 0x400;
            }
        }
#ifdef TARGET_PC
        /* PC: the text's address is a pointer, which the key holds whole (port_decls.h, MenuKey). */
        tex = func_800DF3BC_ovl1(menu_key_text(text), kind);
#else
        tex = func_800DF3BC_ovl1(text, kind);
#endif
        if (tex != 0) {
            func_8000A3B8(&g);
            func_8011CE80_ovl3(&g, tex, &x, &y, 4, func_8011CD58_ovl3(tex, &x, 0x60));
        }
    }
    *arg0 = g;
}
