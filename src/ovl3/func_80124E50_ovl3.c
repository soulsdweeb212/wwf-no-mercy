#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

#ifdef TARGET_PC
/* PC: x and y are MenuRanges, as the functions declared in port_decls.h take them; the box's points are MenuPoints;
 * an entry's +0x68 is a row of D_8014BA98, MenuEntryStyle (its box's points at +0x4); the entries are port_decls.h's
 * MenuEntry (0xA0 bytes on the PC: its addresses from N64 +0x64 on take 8). */
typedef MenuRange Range;
typedef MenuPoint Pos;
typedef MenuEntryStyle Sub;
typedef MenuEntry Part;
#else
typedef struct {
    s32 min;
    s32 max;
} Range;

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

typedef struct {
    u8 pad0[0x56];
    u8 unk56;
    u8 pad57[9];
    u16 unk60;
    u16 unk62;
    s32 unk64;
    Sub *unk68;
} Part;
#endif

typedef struct {
    u8 pad0[0x14];
    s32 unk14;
} Ring;

typedef struct {
    u8 pad0[0x108];
    s16 unk108;
    u8 pad10A[0xC];
    s16 unk116;
    s16 unk118;
    u8 pad11A[6];
    s16 unk120;
} Game;

extern Ring D_800A10E4;
extern Game D_800A9478;

void func_8011BD60_ovl3(Gfx *, s32, s32);
void func_8011EBB0_ovl3(Gfx **, s32, s32, s32, s32, s32);
void func_801249AC_ovl3(Gfx **, Part *, Pos *, s32, s32, s32, s32, s32, s32);

/* func_80124E50_ovl3 - name: drawBracketSlot(gfx, part)
 *
 * Picks the picture and the palette of entrant slot part code & 0xF by the bracket's state D_800A10E4 + 0x14 (1, 2
 * or other), marks the two entrants of the current match (D_800A9478 + 0x116 and + 0x118), and draws it through
 * func_801249AC_ovl3, with the arrow func_8011EBB0_ovl3 over a selected one (inferred).
 *
 * Terms:
 *   part  one thing on a menu screen, a 0x88-byte entry that func_80106B14_ovl3 hands to a drawing function by its kind
 *         (+0x60's high byte): +0x54 its frame count, +0x56 its opacity, +0x57 its highlight, +0x68 the address of a
 *         record whose +0x4 is the part's box (its points: x, y, s, t, an s16 each).
 *
 * Worth knowing:
 *   - When the bracket's state is 1 and the part's +0x62 is not 0, it returns without writing the cursor back, so the
 *     commands it wrote are dropped.
 */
void func_80124E50_ovl3(Gfx **arg0, Part *arg1) {
    Range x;
    Range y;
    Gfx *g;
    s32 n;
    Pos *p;
    s32 flags;
    s32 mode;
    s32 id;
    s32 pal;
    s32 last;
    s32 tex;

    g = *arg0;
    p = arg1->unk68->unk4;
    n = arg1->unk60 & 0xF;
    GW(g++, 0xE7000000, 0);
    func_8011BD60_ovl3(g++, 0, arg1->unk56);
    GW(g++, 0xFC5196A3, 0x112CFE7F);
    flags = arg1->unk60 & 0xFF;
    last = 0;
    mode = 0;
    pal = 0x65;
    if (n == D_800A9478.unk116 || n == D_800A9478.unk118) {
        flags |= 0x100;
    }
    switch (D_800A10E4.unk14) {
    case 1:
        if (arg1->unk62 != 0) {
            return;
        }
        if (D_800A9478.unk120 != 0) {
            GW(g++, 0xE7000000, 0);
            GW(g++, 0xED000128, 0x780304);
            mode = -1;
        } else {
            mode = 1;
        }
        if (n & 1) {
            id = 0x4F;
        } else {
            id = 0x51;
        }
        break;
    case 2:
        pal = 0x66;
        if (n >= 10) {
            id = 0x4D;
            last = 1;
        } else if (n >= 5) {
            id = 0x4F;
        } else {
            id = 0x51;
        }
        break;
    default:
        /* odd and even have the same picture here (the test leaves no code, only stack) */
        if (n & 1) {
            id = 0x4584;
        } else {
            id = 0x4584;
        }
        break;
    }
    if ((flags & 0x100) && (((arg1->unk60 & 0x20) && !(arg1->unk60 & 0x10)) || last)) {
        tex = 0x8119;
        if (last == 0) {
            if (arg1->unk60 & 0x40) {
                tex = (arg1->unk60 & 0x80) ? 0x811A : 0x811B;
            }
        }
        func_8011EBB0_ovl3(&g, tex, 0, D_800A9478.unk108, 0, 0);
    }
    func_801249AC_ovl3(&g, arg1, p, flags, id, pal, 0, 0, mode);
    GW(g++, 0xE7000000, 0);
    if (mode < 0) {
        GW(g++, 0xED000000, 0x7803C0);
    }
    *arg0 = g;
}
