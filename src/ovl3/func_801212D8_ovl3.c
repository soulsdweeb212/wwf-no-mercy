#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 4 uses 0x8014FCF8 for a variable of its own; overlay 3's is D_8014FCF8_ovl3. */
#define D_8014FCF8 D_8014FCF8_ovl3
#endif

#ifndef TARGET_PC /* on PC, port.h defines Gfx, a 16-byte command */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#ifdef TARGET_PC
/* PC: port_decls.h's MenuRange (two s32s), the type of the ranges that func_8011E2B4_ovl3 and func_8011CA60_ovl3 take. */
typedef MenuRange Range;
#else
typedef struct {
    s32 min;
    s32 max;
} Range;
#endif

typedef struct {
    s16 x, y, z;
    u16 flag;
    s16 s, t;
    u8 r, g, b, a;
} Vtx;

#ifdef TARGET_PC
/* PC: the box's points are MenuPoints; an entry's +0x68 is a row of D_8014BA98, MenuEntryStyle (its box's points at
 * +0x4); the entries are port_decls.h's MenuEntry (0xA0 bytes on the PC: its addresses from N64 +0x64 on take 8). */
typedef MenuPoint Pos;
typedef MenuEntryStyle Sub;
#else
typedef struct {
    s16 x, y, z;
    u16 flag;
} Pos;

typedef struct {
    s32 unk0;
    Pos *unk4;
} Sub;
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

#define SHL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))
#define MAXI(a, b) ((a) > (b) ? (a) : (b))
#define MINI(a, b) ((a) < (b) ? (a) : (b))
#define TXL2WORDS_4b(t) MAXI(1, ((t) / 16))
#define CALC_DXT_4b(w) (((1 << 11) + TXL2WORDS_4b(w) - 1) / TXL2WORDS_4b(w))
#ifdef TARGET_PC
/* PC: the image's address goes into the command whole, through port.h's port_dl_write_addr; the call passes a pointer. */
#define SETTIMG(g, fmt, siz, w, i) port_dl_write_addr((Gfx *)(g), SHL(0xFD, 24, 8) | SHL(fmt, 21, 3) | SHL(siz, 19, 2) | SHL((w) - 1, 0, 12), i)
#else
#define SETTIMG(g, fmt, siz, w, i) GW(g, SHL(0xFD, 24, 8) | SHL(fmt, 21, 3) | SHL(siz, 19, 2) | SHL((w) - 1, 0, 12), i)
#endif
#define SETTILE(g, fmt, siz, line, tmem, tile, pal) GW(g, SHL(0xF5, 24, 8) | SHL(fmt, 21, 3) | SHL(siz, 19, 2) | SHL(line, 9, 9) | SHL(tmem, 0, 9), SHL(tile, 24, 3) | SHL(pal, 20, 4))
#define NOPARAM(g, c) GW(g, SHL(c, 24, 8), 0)
#define LOADBLOCK(g, tile, lrs, dxt) GW(g, SHL(0xF3, 24, 8), SHL(tile, 24, 3) | SHL(MINI(lrs, 0x7FF), 12, 12) | SHL(dxt, 0, 12))
#define SETTILESIZE(g, tile, lrs, lrt) GW(g, SHL(0xF2, 24, 8), SHL(tile, 24, 3) | SHL(lrs, 12, 12) | SHL(lrt, 0, 12))

#ifdef TARGET_PC
/* PC: a text's entry is port_decls.h's TextSlot (Img on the N64: +0x04 the image, +0x0C the pitch, +0x0E the height). */
typedef TextSlot Img;
#else
typedef struct {
    s32 unk0;
    void *unk4;
    s32 unk8;
    s16 unkC;
    s16 unkE;
} Img;
#endif

#ifdef TARGET_PC
/* PC: as above. */
typedef MenuEntry Part;
#else
typedef struct {
    u8 pad0[0x56];
    u8 unk56;
    u8 pad57[9];
    union {
        u16 h;
        u8 b[2];
    } unk60;
    u16 unk62;
    u8 pad64[4];
    Sub *unk68;
    u8 pad6C[8];
    s16 unk74;
} Part;
#endif

extern Vtx *D_80158328;
extern s32 D_8014FCF8;
extern s32 D_801582A0[4];
extern s32 D_801581F0[4];

#ifndef TARGET_PC /* on PC, the vertices' address goes into the command whole (port_dl_write_addr) */
u32 func_80034AE0(Vtx *);
#endif
void func_8000A3B8(Gfx **);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DF3BC_ovl1 */
Img *func_800DF3BC_ovl1(u8 *, s32);
#endif
u8 *func_80113814_ovl3(s32, s32);
void func_8011BD60_ovl3(Gfx *, s32, s32);
void func_8011BDC4_ovl3(Vtx *, s32, s32, s32, s32);
void func_8011BF8C_ovl3(Vtx *, s32, s32, s32, s32, s32, s32, s32, s32);
void func_8011CA60_ovl3(Gfx **, Range *, Range *, s32, s32, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8011D894_ovl3 */
s32 func_8011D894_ovl3(Gfx **, Vtx *, s32, s32 *, s32 *, s32, s32, s32);
#endif
void func_8011E2B4_ovl3(Gfx **, s32, s32, s32, Range *, Range *);

/* func_801212D8_ovl3 - name: drawLetterGrid(gfx, part)
 *
 * Draws a grid of characters to pick from (inferred: entering a name): a pulsing frame (D_8014FCF8) round the cell at
 * D_801582A0 (column, row) whose size depends on the grid's kind (+0x60's high byte: 0x40, 0x44, 0x45, 0x48, 0x49 or
 * letters), a badge (func_8011D894_ovl3) when the part's bit 0x40 is clear, a scroll bar when D_801581F0[1] is 7 or
 * more, and six lines of 64 characters of func_80113814_ovl3's text, 14 pixels apart.
 *
 * Terms:
 *   part  one thing on a menu screen, a 0x88-byte entry that func_80106B14_ovl3 hands to a drawing function by its kind
 *         (+0x60's high byte): +0x54 its frame count, +0x56 its opacity, +0x57 its highlight, +0x68 the address of a
 *         record whose +0x4 is the part's box (its points: x, y, s, t, an s16 each).
 *
 * Worth knowing:
 *   - It raises D_8014FCF8 by one each time.
 *   - func_80113814_ovl3 returns the text's address: this file declares it as returning a u8 *, its definition as an
 *     s32.
 */
void func_801212D8_ovl3(Gfx **arg0, Part *arg1) {
    Range x;
    Range y;
    Gfx *g;
    s32 w;
    s32 h;
    Pos *pos;
    Vtx *v;
    Img *tex;
    u8 *text;
    s32 kind;
    s32 n;
    s32 state;
    s32 flags;
    s32 i;
    u8 d;

    g = *arg0;
    D_8014FCF8++;
    GW(g++, 0xE7000000, 0);
    GW(g++, 0xFC5196A3, 0x112CFE7F);
    func_8011BD60_ovl3(g++, 0, arg1->unk56 / 2);
    pos = arg1->unk68->unk4;
#ifdef TARGET_PC
    /* PC: MenuEntry's +0x60 is one u16; the N64 reads its low byte, +0x61 */
    kind = arg1->unk60 & 0xFF;
#else
    kind = arg1->unk60.b[1];
#endif
    if (kind == 0x45) {
        n = arg1->unk74;
    } else {
        n = arg1->unk62;
    }
    if (D_801582A0[0] < 15) {
        switch (kind) {
        case 0x40:
            x.min = D_801582A0[0] * 208 / 5;
            x.max = (D_801582A0[0] + 1) * 208 / 5;
            break;
        case 0x44:
        case 0x48:
            x.min = D_801582A0[0] * 208 / 6;
            x.max = (D_801582A0[0] + 1) * 208 / 6;
            break;
        case 0x45:
            x.min = D_801582A0[0] * 208 / 7;
            x.max = (D_801582A0[0] + 1) * 208 / 7;
            break;
        case 0x49:
            x.min = D_801582A0[0] * 208 / 3;
            x.max = (D_801582A0[0] + 1) * 208 / 3;
            break;
        default:
            x.min = D_801582A0[0] * 2;
            if (kind & 0x80) {
                x.min += 2;
            } else {
                if (D_801582A0[0] >= 5) {
                    x.min++;
                }
                if (D_801582A0[0] >= 10) {
                    x.min++;
                }
            }
            x.max = x.min + 2;
            x.min = x.min * 208 / 32;
            x.max = x.max * 208 / 32;
            break;
        }
        y.min = D_801582A0[1] * 2;
        y.max = y.min + 2;
        y.min *= 7;
        y.max *= 7;
        d = (D_8014FCF8 / 2 & 3) + 3;
#ifdef TARGET_PC
        /* PC: the vertices' address through port.h's port_dl_write_addr; the N64 writes the physical address (func_80034AE0). */
        port_dl_write_addr(g++, 0x0100C040, D_80158328); /* VTX: 12 vertices at D_80158328 into slots 20 to 31 */
#else
        GW(g++, 0x0100C040, func_80034AE0(D_80158328));
#endif
        func_8011BF8C_ovl3(D_80158328++, x.min - 5, y.min - 5, x.max + 5, y.max + 5, 0, 0, 0x18, 0x18);
        D_80158328 += 3;
        v = D_80158328;
        func_8011BF8C_ovl3(D_80158328++, x.min - d, y.min - d, x.max + d, y.max + d, 0, 0, 0x40, 0x40);
        D_80158328 += 3;
        func_8011BDC4_ovl3(D_80158328++, x.min - d + 1, y.min - d + 1, x.max + d - 1, y.max + d - 1);
        D_80158328 += 3;
#ifdef TARGET_PC
        /* PC: as above */
        state = (arg1->unk60 & 0x40) ? -1 : 1;
#else
        state = (arg1->unk60.h & 0x40) ? -1 : 1;
#endif
    } else {
        state = 0;
    }
    GW(g++, 0xE3001201, 0x2000);
    if (state > 0 && func_8011D894_ovl3(&g, v, 0x459A, &w, &h, 10, 0xFF, -1) != 0) {
        GW(g++, 0x07303236, 0x303634);
        GW(g++, 0xE3001001, 0x8000);
        GW(g++, 0xFA000000, arg1->unk56);
    }
    func_8011BD60_ovl3(g++, 0, arg1->unk56);
    if (state != 0 && D_801581F0[1] >= 7) {
        x.min = pos[2].x;
        y.min = pos[2].y;
        x.max = pos[3].x;
        y.max = pos[3].y;
        func_8011E2B4_ovl3(&g, n, 6, D_801581F0[1], &x, &y);
    }
    func_8000A3B8(&g);
    text = func_80113814_ovl3(kind, n);
    if (text != NULL) {
        GW(g++, 0xE3001201, 0);
        flags = (kind & 0x40) ? 0x30 : 0x34;
        x.min = pos[4].x;
        x.max = pos[5].x;
        for (i = 0; i < 6; i++) {
#ifdef TARGET_PC
            /* PC: each line of the text goes to func_800DF3BC_ovl1 as a text's key (port_decls.h, MenuKey). */
            tex = func_800DF3BC_ovl1(menu_key_text(text + i * 64), flags);
#else
            tex = func_800DF3BC_ovl1(text + i * 64, flags);
#endif
            if (tex != NULL) {
#ifdef TARGET_PC
                /* PC: the entry's fields by TextSlot's names; the image's address goes into SETTIMG whole, where the
                 * N64 writes it less 0x80000000. */
                SETTIMG(g++, 2, 2, 1, tex->image);
                SETTILE(g++, 2, 2, 0, 0, 7, 0);
                NOPARAM(g++, 0xE6);
                LOADBLOCK(g++, 7, (((tex->pitch * tex->height) + 3) >> 2) - 1, CALC_DXT_4b(tex->pitch));
                NOPARAM(g++, 0xE7);
                SETTILE(g++, 2, 0, (((tex->pitch) >> 1) + 7) >> 3, 0, 0, 0);
                SETTILESIZE(g++, 0, (tex->pitch - 1) << 2, (tex->height - 1) << 2);
#else
                SETTIMG(g++, 2, 2, 1, (u8 *)tex->unk4 - 0x80000000);
                SETTILE(g++, 2, 2, 0, 0, 7, 0);
                NOPARAM(g++, 0xE6);
                LOADBLOCK(g++, 7, (((tex->unkC * tex->unkE) + 3) >> 2) - 1, CALC_DXT_4b(tex->unkC));
                NOPARAM(g++, 0xE7);
                SETTILE(g++, 2, 0, (((tex->unkC) >> 1) + 7) >> 3, 0, 0, 0);
                SETTILESIZE(g++, 0, (tex->unkC - 1) << 2, (tex->unkE - 1) << 2);
#endif
                y.min = i * 14;
                y.max = (i + 1) * 14;
                if (i == 2) {
                    y.min--;
                }
                func_8011CA60_ovl3(&g, &x, &y, 0, 0, 0xE1, 0x11);
            }
        }
    }
    GW(g++, 0xE7000000, 0);
    *arg0 = g;
}
