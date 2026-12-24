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
/* PC: Pos is a point of a part's box, port_decls.h's MenuPoint, which the functions declared there take. */
typedef MenuPoint Pos;
#else
typedef struct {
    s16 x, y, s, t;
} Pos;
#endif

#ifdef TARGET_PC
/* PC: an entry's +0x68 is a row of D_8014BA98, MenuEntryStyle (its box's points at +0x4); the entries are
 * port_decls.h's MenuEntry (0xA0 bytes on the PC: its addresses from N64 +0x64 on take 8). */
typedef MenuEntryStyle Sub;
typedef MenuEntry Part;
#else
typedef struct {
    s32 unk0;
    Pos *unk4;
} Sub;

typedef struct {
    u8 pad0[0x48];
    s16 unk48;
    u8 pad4A[0xA];
    s16 unk54;
    u8 unk56;
    u8 unk57;
    u8 pad58[8];
    u16 unk60;
    u16 unk62;
    s32 unk64;
    Sub *unk68;
    u8 pad6C[8];
    s16 unk74;
} Part;
#endif

extern u16 D_80148168[];
extern u16 D_801487CC[];
extern u8 D_80105E18[];
#ifdef TARGET_PC
/* PC: D_80105E3A is the second of the two names of 0x22 bytes at D_80105E18 (func_8014130C_ovl3), the only variable
 * there. */
#define D_80105E3A (D_80105E18 + 0x22)
#else
extern u8 D_80105E3A[];
#endif
extern u8 *D_80106510;

u8 *func_8000A830(s32, s32);
void func_8000A3B8(Gfx **);
void func_800DAC40_ovl1(s32, Range *, Range *);
#ifdef TARGET_PC
/* PC: port_decls.h declares func_800DD740_ovl1, func_800DF3BC_ovl1, func_800E06D8_ovl1, func_8011CE80_ovl3,
 * func_80122B40_ovl3 and func_8013DD9C_ovl3. func_80127120_ovl3 returns a u8 pointer, as its definition does. */
void func_8011BD60_ovl3(Gfx *, s32, s32);
void func_8011CA60_ovl3(Gfx **, Range *, Range *, s32, s32, s32, s32);
u8 *func_80127120_ovl3(s32);
s32 func_80127880_ovl3(s32, s32);
void func_801278DC_ovl3(Gfx **, Part *, s32, s32, s32, s32);
#else
u8 *func_800DD740_ovl1(s32);
s32 func_800DF3BC_ovl1(u8 *, s32);
s32 func_800E06D8_ovl1(Gfx **, s32);
void func_8011BD60_ovl3(Gfx *, s32, s32);
void func_8011CA60_ovl3(Gfx **, Range *, Range *, s32, s32, s32, s32);
void func_8011CE80_ovl3(Gfx **, s32, Range *, Range *, s32, s32);
void func_80122B40_ovl3(Gfx **, Part *, Pos *, s32, s32);
u8 *func_80127120_ovl3(s32);
s32 func_80127880_ovl3(s32, s32);
void func_801278DC_ovl3(Gfx **, Part *, s32, s32, s32, s32);
s32 func_8013DD9C_ovl3(s32);
#endif

/* func_80127DCC_ovl3 - name: drawFieldPart(gfx, part)
 *
 * Draws a field of a settings or career screen (inferred): its back of D_801487CC's picture, its character
 * (func_80122B40_ovl3), and its value: a text (func_80127120_ovl3, a wrestler's name, D_80106510, D_80105E18,
 * D_80105E3A), a number drawn as digits (the part's +0x74, for 0x5104 and 0x5105), or a list (func_801278DC_ovl3)
 * while it opens (+0x48, +0x62). Its width grows with func_8013DD9C_ovl3's count (up to 20).
 *
 * Terms:
 *   part  one thing on a menu screen, a 0x88-byte entry that func_80106B14_ovl3 hands to a drawing function by its kind
 *         (+0x60's high byte): +0x54 its frame count, +0x56 its opacity, +0x57 its highlight, +0x68 the address of a
 *         record whose +0x4 is the part's box (its points: x, y, s, t, an s16 each).
 */
void func_80127DCC_ovl3(Gfx **arg0, Part *arg1) {
    Range x;
    Range y;
    Gfx *g;
    Pos *p;
    s32 n;
    s32 t;
    s32 w;
    s32 flags;
    s32 id;
#ifdef TARGET_PC
    /* PC: the text is a key (port_decls.h, MenuKey): the address of its characters, or a number drawn as digits,
     * which the N64 keeps in the same u8 pointer; 0 is no text. */
    MenuKey text;
#else
    u8 *text;
#endif
    s32 kind;
    s32 scale;
    s32 count;
    s32 s;
    s32 pic;
#ifdef TARGET_PC
    /* PC: the drawn text's entry is a TextSlot (an s32 on the N64). */
    TextSlot *tex;
#else
    s32 tex;
#endif

    flags = 0x8030;
    g = *arg0;
    p = arg1->unk68->unk4;
    id = arg1->unk60 & 0xFF7F;
    kind = -1;
#ifdef TARGET_PC
    /* PC: each text becomes its key (port_decls.h, MenuKey): an address through menu_key_text, or through
     * menu_key_text_or_none where it can be NULL (func_80127120_ovl3, and the pointer D_80106510, which overlay 1
     * sets at run time), and a number tagged 0xC0000000 through menu_key_number; 0 is no text. The block holds the
     * whole statement, so that each version keeps its braces. */
    text = 0;
    if (id >= 0x510D && id <= 0x5110) {
        text = menu_key_text_or_none(func_80127120_ovl3(id));
    } else {
        switch (id) {
        case 0x5100:
            text = menu_key_text(func_8000A830(arg1->unk62 & 0xFFF, (arg1->unk62 >> 12) & 3));
            break;
        case 0x5101:
            text = menu_key_text_or_none(D_80106510);
            break;
        case 0x5102:
            text = menu_key_text(D_80105E18);
            break;
        case 0x5103:
            text = menu_key_text(D_80105E3A);
            break;
        case 0x5104:
            text = menu_key_number(arg1->unk74);
            if (arg1->unk74 >= 0x60) {
                text = menu_key_text(func_800DD740_ovl1(0xF316));
            } else {
                flags |= 0x800;
            }
            kind = 0;
            break;
        case 0x5105:
            text = menu_key_number(arg1->unk74);
            if (arg1->unk74 >= 0x19B) {
                text = menu_key_text(func_800DD740_ovl1(0xF316));
            } else {
                flags |= 0x840;
            }
            kind = 1;
            break;
        case 0x5106:
            kind = 2;
            break;
        case 0x5107:
            kind = 3;
            break;
        case 0x5108:
            kind = 4;
            break;
        case 0x5109:
            kind = 5;
            break;
        case 0x510A:
            kind = 6;
            break;
        default:
            return;
        }
    }
#else
    text = NULL;
    if (id >= 0x510D && id <= 0x5110) {
        text = func_80127120_ovl3(id);
    } else {
        switch (id) {
        case 0x5100:
            text = func_8000A830(arg1->unk62 & 0xFFF, (arg1->unk62 >> 12) & 3);
            break;
        case 0x5101:
            text = D_80106510;
            break;
        case 0x5102:
            text = D_80105E18;
            break;
        case 0x5103:
            text = D_80105E3A;
            break;
        case 0x5104:
            text = (u8 *)(arg1->unk74 | 0xC0000000);
            if (arg1->unk74 >= 0x60) {
                text = func_800DD740_ovl1(0xF316);
            } else {
                flags |= 0x800;
            }
            kind = 0;
            break;
        case 0x5105:
            text = (u8 *)(arg1->unk74 | 0xC0000000);
            if (arg1->unk74 >= 0x19B) {
                text = func_800DD740_ovl1(0xF316);
            } else {
                flags |= 0x840;
            }
            kind = 1;
            break;
        case 0x5106:
            kind = 2;
            break;
        case 0x5107:
            kind = 3;
            break;
        case 0x5108:
            kind = 4;
            break;
        case 0x5109:
            kind = 5;
            break;
        case 0x510A:
            kind = 6;
            break;
        default:
            return;
        }
    }
#endif
    scale = 0;
    if (kind >= 0) {
#ifdef TARGET_PC
        /* PC: the character's text as a key, as above. */
        if (kind != 6 && text == 0) {
            text = menu_key_text(func_800DD740_ovl1(func_80127880_ovl3(kind, arg1->unk74)));
        }
#else
        if (kind != 6 && text == NULL) {
            text = func_800DD740_ovl1(func_80127880_ovl3(kind, arg1->unk74));
        }
#endif
        if (arg1->unk62 != 0) {
            scale = -arg1->unk48;
            if (scale <= 0) {
                scale += 0x7F;
            }
        }
    }
    count = func_8013DD9C_ovl3(id);
    if (count == 0) {
        return;
    }
    pic = D_801487CC[id & 0x7F];
    x.min = p[4].x;
    y.min = p[4].y;
    x.max = p[5].x;
    y.max = p[5].y;
    if (count < 20) {
        x.max = x.min + (x.max - x.min) * count / 20;
    }
    w = x.max;
    if (pic != 0) {
        GW(g++, 0xFC5196A3, 0x112CFE7F);
        x.min = p[2].x;
        s = p[3].s;
        n = (pic & 0xFF) * 2;
        t = p[3].t;
        if (arg1->unk57 != 0) {
            if (arg1->unk60 & 0x80) {
                func_8011BD60_ovl3(g++, arg1->unk57, arg1->unk56 * (arg1->unk48 > 0 ? arg1->unk48 : arg1->unk48 + 0x7F) / 127);
            } else {
                func_8011BD60_ovl3(g++, arg1->unk57, arg1->unk56);
            }
        }
        func_800E06D8_ovl1(&g, D_80148168[n]);
        if (scale == 0) {
            func_800DAC40_ovl1(arg1->unk54, &x, &y);
        }
        func_8011CA60_ovl3(&g, &x, &y, 0, 0, s, t);
        if (arg1->unk57 != 0) {
            if (arg1->unk60 & 0x80) {
                func_8011BD60_ovl3(g++, 0, arg1->unk56 * (arg1->unk48 > 0 ? arg1->unk48 : arg1->unk48 + 0x7F) / 127);
            } else {
                func_8011BD60_ovl3(g++, 0, arg1->unk56);
            }
        }
        if (id == 0x5100) {
            func_80122B40_ovl3(&g, arg1, p, ((arg1->unk62 >> 12) & 3) + 0xF072, 0);
        } else if (D_80148168[n + 1] != 0) {
            func_80122B40_ovl3(&g, arg1, p, D_80148168[n + 1], 0);
        }
        func_8011BD60_ovl3(g++, 0, arg1->unk56);
    }
    s = p[5].s;
    if (count < 20) {
        s = s * count / 20;
    }
#ifdef TARGET_PC
    /* PC: the text is already a key, as above, so the test is against 0; the block holds the whole statement. */
    if (scale != 0) {
        func_801278DC_ovl3(&g, arg1, scale, kind, w, s);
    } else if (text != 0) {
        tex = func_800DF3BC_ovl1(text, flags);
        if (tex != 0) {
            func_8000A3B8(&g);
            x.max -= 4;
            x.min = p[4].x;
            func_8011CE80_ovl3(&g, tex, &x, &y, 0, s);
        }
    }
#else
    if (scale != 0) {
        func_801278DC_ovl3(&g, arg1, scale, kind, w, s);
    } else if (text != NULL) {
        tex = func_800DF3BC_ovl1(text, flags);
        if (tex != 0) {
            func_8000A3B8(&g);
            x.max -= 4;
            x.min = p[4].x;
            func_8011CE80_ovl3(&g, tex, &x, &y, 0, s);
        }
    }
#endif
    *arg0 = g;
}
