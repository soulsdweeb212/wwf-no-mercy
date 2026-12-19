#include "common.h"

#ifdef TARGET_PC
/* PC: a command is port.h's 16-byte Gfx. */
typedef Gfx G;
#else
typedef struct { u32 w0, w1; } G;
#endif

#define SHL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))
#define MAXI(a, b) ((a) > (b) ? (a) : (b))
#define MINI(a, b) ((a) < (b) ? (a) : (b))
#define PHYS(x) ((u32)((char *)(x) - k0))
#define TXL2WORDS(t, b) MAXI(1, ((t) * (b) / 8))
#define CALC_DXT(w, b) (((1 << 11) + TXL2WORDS(w, b) - 1) / TXL2WORDS(w, b))
#define TXL2WORDS_4b(t) MAXI(1, ((t) / 16))
#define CALC_DXT_4b(w) (((1 << 11) + TXL2WORDS_4b(w) - 1) / TXL2WORDS_4b(w))
#ifdef TARGET_PC
/* PC: the second word holds an address whole (port.h, DL_ADDR). */
#define SETTIMG(g, fmt, siz, w, i) { G *_g = (g); _g->w0 = SHL(0xFD, 24, 8) | SHL(fmt, 21, 3) | SHL(siz, 19, 2) | SHL((w) - 1, 0, 12); _g->w1 = (i); }
#else
#define SETTIMG(g, fmt, siz, w, i) { G *_g = (g); _g->w0 = SHL(0xFD, 24, 8) | SHL(fmt, 21, 3) | SHL(siz, 19, 2) | SHL((w) - 1, 0, 12); _g->w1 = (u32)(i); }
#endif
#define SETTILE(g, fmt, siz, line, tmem, tile, pal) { G *_g = (g); _g->w0 = SHL(0xF5, 24, 8) | SHL(fmt, 21, 3) | SHL(siz, 19, 2) | SHL(line, 9, 9) | SHL(tmem, 0, 9); _g->w1 = SHL(tile, 24, 3) | SHL(pal, 20, 4); }
#define NOPARAM(g, c) { G *_g = (g); _g->w0 = SHL(c, 24, 8); _g->w1 = 0; }
#define LOADBLOCK(g, tile, lrs, dxt) { G *_g = (g); _g->w0 = SHL(0xF3, 24, 8); _g->w1 = SHL(tile, 24, 3) | SHL(MINI(lrs, 0x7FF), 12, 12) | SHL(dxt, 0, 12); }
#define LOADTLUT(g, tile, count) { G *_g = (g); _g->w0 = SHL(0xF0, 24, 8); _g->w1 = SHL(tile, 24, 3) | SHL(count, 14, 10); }
#define SETTILESIZE(g, tile, lrs, lrt) { G *_g = (g); _g->w0 = SHL(0xF2, 24, 8); _g->w1 = SHL(tile, 24, 3) | SHL(lrs, 12, 12) | SHL(lrt, 0, 12); }

typedef struct {
    s32 unk0;
    void *unk4;
    s32 unk8;
    s16 unkC;
    s16 unkE;
} Img;

void func_8000A3B8(G **);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DF3BC_ovl1 */
Img *func_800DF3BC_ovl1(s32, s32);
#endif

/* func_800E0E04_ovl1 - name: loadText(gfx, text, flags)
 *
 * Finds the text in overlay 1's cache, drawing it with flags if needed (func_800DF3BC_ovl1; a key that is not a text
 * is taken as a number and drawn as digits), and writes at *gfx the commands that load its image as a 4-bit texture.
 * With flags not negative it first loads the texts' palette (func_8000A3B8). Returns the text's slot, or NULL.
 */
#ifdef TARGET_PC
/* PC: text is a MenuKey: menu_key_is_text replaces the N64's test of its sign, and menu_key_number its tag, on the
 * number's low 22 bits as the N64 keeps them (MENU_KEY_NUMBER_MASK; port_decls.h). The text's entry is port_decls.h's TextSlot (Img on the N64): image +0x04, pitch +0x0C, height
 * +0x0E. Its image's address goes into SETTIMG whole, through DL_ADDR. */
TextSlot *func_800E0E04_ovl1(G **arg0, MenuKey text, s32 flags) {
    G *g = *arg0;
    TextSlot *slot;

    if (menu_key_is_text(text)) {
        slot = func_800DF3BC_ovl1(text, flags);
    } else {
        u32 number = (u32)text & MENU_KEY_NUMBER_MASK;
        slot = func_800DF3BC_ovl1(menu_key_number(number), flags);
    }

    if (slot == NULL) {
        return NULL;
    }
    if (flags >= 0) {
        func_8000A3B8(&g);
    }
    SETTIMG(g++, 2, 2, 1, DL_ADDR(slot->image));
    SETTILE(g++, 2, 2, 0, 0, 7, 0);
    NOPARAM(g++, 0xE6);
    LOADBLOCK(g++, 7, (((slot->pitch * slot->height) + 3) >> 2) - 1, CALC_DXT_4b(slot->pitch));
    NOPARAM(g++, 0xE7);
    SETTILE(g++, 2, 0, (((slot->pitch) >> 1) + 7) >> 3, 0, 0, 0);
    SETTILESIZE(g++, 0, (slot->pitch - 1) << 2, (slot->height - 1) << 2);
    *arg0 = g;
    return slot;
}
#else
Img *func_800E0E04_ovl1(G **arg0, s32 arg1, s32 arg2) {
    G *g = *arg0;
    u32 k0;
    s32 a;
    Img *p;

    if (arg1 < 0) {
        p = func_800DF3BC_ovl1(arg1, arg2);
    } else {
        p = func_800DF3BC_ovl1((arg1 & 0x3FFFFF) | 0xC0000000, arg2);
    }

    if (p == NULL) {
        return NULL;
    }
    k0 = 0x80000000;
    if (arg2 >= 0) {
        func_8000A3B8(&g);
    }
    {
        s32 pad[2];

    SETTIMG(g++, 2, 2, 1, PHYS(p->unk4));
    SETTILE(g++, 2, 2, 0, 0, 7, 0);
    NOPARAM(g++, 0xE6);
    LOADBLOCK(g++, 7, (((p->unkC * p->unkE) + 3) >> 2) - 1, CALC_DXT_4b(p->unkC));
    NOPARAM(g++, 0xE7);
    SETTILE(g++, 2, 0, (((p->unkC) >> 1) + 7) >> 3, 0, 0, 0);
    SETTILESIZE(g++, 0, (p->unkC - 1) << 2, (p->unkE - 1) << 2);
    }
    *arg0 = g;
    return p;
}
#endif
