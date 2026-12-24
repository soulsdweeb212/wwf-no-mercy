#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

#ifdef TARGET_PC
/* PC: the box's points are MenuPoints; an entry's +0x68 is a row of D_8014BA98, MenuEntryStyle (its box's points at
 * +0x4); the entries are port_decls.h's MenuEntry (0xA0 bytes on the PC: its addresses from N64 +0x64 on take 8). */
typedef MenuPoint Pos;
typedef MenuEntryStyle Sub;
typedef MenuEntry Part;
#else
typedef struct {
    s16 x, y, z;
    u16 flag;
} Pos;

typedef struct {
    s32 unk0;
    Pos *unk4;
} Sub;

typedef struct {
    u8 pad0[0x48];
    s16 unk48;
    u8 pad4A[2];
    s8 unk4C;
    u8 pad4D[7];
    s16 unk54;
    u8 pad56[0xA];
    u16 unk60;
    u16 unk62;
    s32 unk64;
    Sub *unk68;
    u8 pad6C[8];
    s16 unk74;
    s16 unk76;
} Part;
#endif

extern u8 D_801056B8[];
extern u8 *D_80105B64;
extern u16 *D_801064A8;
extern u16 D_8014E1AC[];

#ifdef TARGET_PC
/* PC: port_decls.h declares func_800DD740_ovl1. func_80129144_ovl3 takes the text as a key (port_decls.h, MenuKey),
 * as its definition does. */
void func_8011EBB0_ovl3(Gfx **, s32, s32, s32, s32, s32);
void func_80129144_ovl3(Gfx **gfx, Pos *points, s32 last, MenuKey text, s32 width, s32 offsetY, s32 flags);
#else
s32 func_800DD740_ovl1(s32);
void func_8011EBB0_ovl3(Gfx **, s32, s32, s32, s32, s32);
void func_80129144_ovl3(Gfx **, Pos *, s32, s32, s32, s32, s32);
#endif
void func_80129320_ovl3(Gfx **, Part *, s32, u8, s32, s32);
void func_80129438_ovl3(Gfx **, Part *, s32, u8, s32, s32);
void func_80129750_ovl3(Gfx **, Part *, s32, s32, s32);
void func_8012990C_ovl3(Gfx **, Part *, s32, s32, s32);
void func_80129B2C_ovl3(Gfx **, Part *, s32);
s32 func_80129C90_ovl3(Gfx **, Part *, s32);

/* func_80129E08_ovl3 - name: drawMoveList(gfx, part, index)
 *
 * Draws a list of moves by the part's kind 0x5800 to 0x5B00 (inferred): the head (func_8012990C_ovl3 and a
 * character of D_8014E1AC), the rows (func_80129320_ovl3, func_80129438_ovl3) scrolling in as the part's +0x48
 * counts, and the scroll bar (func_80129B2C_ovl3).
 *
 * Terms:
 *   part  one thing on a menu screen, a 0x88-byte entry that func_80106B14_ovl3 hands to a drawing function by its kind
 *         (+0x60's high byte): +0x54 its frame count, +0x56 its opacity, +0x57 its highlight, +0x68 the address of a
 *         record whose +0x4 is the part's box (its points: x, y, s, t, an s16 each).
 *
 * Worth knowing:
 *   - In kind 0x5900 it reads row without setting it: that is the caller's s2, func_80106B14_ovl3's cursor address,
 *     which is negative as an s32, so the rows' loop draws nothing. In the rows it also reads color, a stack word it
 *     never writes.
 */
void func_80129E08_ovl3(Gfx **arg0, Part *arg1, s32 arg2) {
    Gfx *g;
    Pos *p;
    s32 kind;
#ifdef TARGET_PC
    /* PC: the N64 code reads color, and row in case 0x5900, without setting them, as the ROM does. color is a stack
     * word that no instruction of this function writes (lw 0x3C(sp)): the PC takes 0 (inferred). row is s2, which
     * holds the caller's s2: func_80106B14_ovl3, the only caller, keeps its cursor's address there (addu s2, a0,
     * zero), an address that is negative as an s32, so the test row < 0 skips every pass of the loop. The PC starts
     * row at -1 to skip them too (0, which the port's -ftrivial-auto-var-init=zero would give, draws row 0). */
    s32 color = 0;
    s32 t;
    s32 n;
    s32 rows;
    s32 i;
    s32 j;
    s32 row = -1;
#else
    s32 color; /* never set */
    s32 t;
    s32 n;
    s32 rows;
    s32 i;
    s32 j;
    s32 row;
#endif
    s32 dy;
    s32 flags;

    g = *arg0;
    p = arg1->unk68->unk4;
    t = arg1->unk48 > 0 ? arg1->unk48 : arg1->unk48 + 0x7F;
    kind = arg1->unk60 & 0xFF00;
    switch (kind) {
    case 0x5800:
        flags = (arg2 == 6) * 4;
        func_8012990C_ovl3(&g, arg1, 0x5800, 0, flags);
        func_80129C90_ovl3(&g, arg1, 1);
#ifdef TARGET_PC
        /* PC: the character's text is an address, which the key holds whole (port_decls.h, MenuKey). */
        func_80129144_ovl3(&g, p + 12, 1, menu_key_text(func_800DD740_ovl1(D_8014E1AC[arg2])), 0x90, 0, 0x8033);
#else
        func_80129144_ovl3(&g, p + 12, 1, func_800DD740_ovl1(D_8014E1AC[arg2]), 0x90, 0, 0x8033);
#endif
        break;
    case 0x5900:
        if (arg1->unk48 == 0 || arg1->unk62 != 0) {
            func_8012990C_ovl3(&g, arg1, 0x5800, 0, 1);
            func_80129C90_ovl3(&g, arg1, 1);
#ifdef TARGET_PC
            /* PC: the character's text as a key, as above. */
            func_80129144_ovl3(&g, p + 12, 2, menu_key_text(func_800DD740_ovl1(0xF2A3 + arg2)), 0x90, 0, 0x8033);
#else
            func_80129144_ovl3(&g, p + 12, 2, func_800DD740_ovl1(0xF2A3 + arg2), 0x90, 0, 0x8033);
#endif
        }
        if (arg1->unk76 > 8) {
            rows = 8;
        } else {
            rows = arg1->unk76;
        }
        for (i = 16; i > 0; i--) {
            s32 h;

            /* row is not set in this case (the ROM does not set it either) */
            if (row < 0 || row >= rows) {
                continue;
            }
            h = t * 19;
            dy = row * h / 127;
            if (arg1->unk48 == 0 && row == arg1->unk4C) {
                func_8011EBB0_ovl3(&g, 0x8116, 0, arg1->unk54, 0, dy);
            }
            if (row == arg1->unk4C) {
                flags = arg1->unk48 != 0;
            } else {
                flags = 2;
            }
            func_8012990C_ovl3(&g, arg1, kind, dy, flags);
            func_80129C90_ovl3(&g, arg1, 1);
            func_80129320_ovl3(&g, arg1, D_801056B8[arg1->unk74 + row], arg2, dy, 1);
        }
        if (arg1->unk76 > 8) {
            func_80129B2C_ovl3(&g, arg1, t * 152 / 127);
        }
        break;
    case 0x5A00:
        /* from here on arg2 is the first line shown */
        arg2 = arg1->unk74;
        if ((arg1->unk62 & 0x8000) && arg1->unk48 == 0) {
            n = 0;
        } else {
            n = arg1->unk76;
        }
        if (n == 0) {
            rows = 1;
            arg2 += arg1->unk4C;
        } else {
            rows = n;
            if (rows >= 6) {
                rows = 6;
            }
        }
        for (i = 12; i > 0; i--) {
            s32 h;

            if (i & 1) {
                row = arg1->unk4C - (i >> 1);
            } else {
                row = arg1->unk4C + (i >> 1);
            }
            if (row < 0 || row >= rows) {
                continue;
            }
            h = t * 25;
            dy = row * h / 127;
            if (arg1->unk48 == 0 && !(arg1->unk62 & 0x8000) && row == arg1->unk4C) {
                func_8011EBB0_ovl3(&g, 0x8117, 0, arg1->unk54, 0, dy);
            }
            if (row == arg1->unk4C) {
                flags = arg1->unk48 != 0;
            } else {
                flags = 2;
            }
            if (arg1->unk62 & 0x8000) {
                flags |= 3;
            }
            row += arg2;
            if (D_801064A8[D_80105B64[row]] & 0x1000) {
                flags |= 4;
            }
            func_8012990C_ovl3(&g, arg1, kind, dy, flags);
            for (j = 0; j < 2; j++) {
                func_80129C90_ovl3(&g, arg1, j | color);
                func_80129438_ovl3(&g, arg1, row + 1, D_80105B64[row], dy, j);
            }
        }
        if (n > 6) {
            func_80129B2C_ovl3(&g, arg1, t * 150 / 127);
        }
        break;
    case 0x5B00:
        arg2 = arg1->unk74;
        if ((arg1->unk62 & 0x8000) && arg1->unk48 == 0) {
            n = 0;
        } else {
            n = arg1->unk76;
        }
        if (n == 0) {
            rows = 1;
            arg2 += arg1->unk4C;
        } else {
            rows = n;
            if (rows > 9) {
                rows = 9;
            }
        }
        for (i = 19; i > 0; i--) {
            s32 h;

            if (i & 1) {
                row = arg1->unk4C - (i >> 1);
            } else {
                row = arg1->unk4C + (i >> 1);
            }
            if (row < 0 || row >= rows) {
                continue;
            }
            h = t * 13;
            dy = row * h / 127;
            if (arg1->unk48 == 0 && row == arg1->unk4C && n != 0) {
                func_8011EBB0_ovl3(&g, 0x8118, 0, arg1->unk54, 0, dy);
            }
            flags = (arg1->unk62 & 0x8000) ? 3 : 0;
            if (row == arg1->unk4C) {
                if (arg1->unk48 != 0) {
                    flags |= 1;
                }
            } else {
                flags |= 2;
            }
            func_8012990C_ovl3(&g, arg1, kind, dy, flags);
            for (j = 0; j < 2; j++) {
                func_80129C90_ovl3(&g, arg1, j);
                func_80129750_ovl3(&g, arg1, arg2 + row, dy, j | 0x30);
            }
        }
        if (n > 9) {
            func_80129B2C_ovl3(&g, arg1, t * 117 / 127);
        }
        break;
    }
    *arg0 = g;
}
