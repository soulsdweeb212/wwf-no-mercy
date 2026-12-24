#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif

#ifndef TARGET_PC /* on PC, port.h defines Gfx, a 16-byte command */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

typedef struct {
    u8 pad0[0x68];
    s16 unk68;
    s16 unk6A;
} S800A8458;

typedef struct {
    u8 pad0[2];
    u16 unk2;
} S800A4038;

typedef struct {
    u8 pad0[3];
    s8 unk3;
} S800A8958;

typedef struct {
    u8 pad0[0x2458];
    u8 unk2458;
    u8 unk2459;
    u8 unk245A;
    u8 unk245B;
} S800A1974;

#ifdef TARGET_PC
/* PC: the entries are port_decls.h's MenuEntry (0xA0 bytes on the PC: its addresses from N64 +0x64 on take 8). */
typedef MenuEntry Part;
#else
typedef struct {
    u8 pad0[0x4C];
    s8 unk4C;
} Part;
#endif

extern S800A8458 D_800A8458;
#ifdef TARGET_PC
/* PC: D_800A4038 and D_800A8958 are arrays of s32, an entrant's wrestler and costume (as the other files declare
 * them); the N64 reads entrant 0's low 16 bits at +0x2 (lhu) and low byte at +0x3 (lb).
 * +0x2458 to +0x245B of D_800A1974 are +0xC to +0xF of the first of the four rows at D_800A3DC0 (port_decls.h's
 * EntrantRow, as func_800EE084_ovl1 declares it), a variable of its own: that row's unk3[9] to unk3[12]. */
extern s32 D_800A4038[];
extern s32 D_800A8958[];
extern EntrantRow D_800A3DC0[];
#else
extern S800A4038 D_800A4038;
extern S800A8958 D_800A8958;
extern S800A1974 D_800A1974;
#endif
extern char D_8014A6C0[][3];
#ifdef TARGET_PC
/* PC: D_8015A0B4 is +0x14 of menu screen 24 of D_80158360 (port_decls.h's MenuScreen): its entries. */
#define D_8015A0B4 (D_80158360[24].unk14)
#else
extern Part *D_8015A0B4;
#endif
extern s32 D_80158160;
extern s32 D_8015829C;
s8 func_8000AB9C(s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000A830 */
char *func_8000A830(s32, s32);
#endif
void func_80114294_ovl3(Gfx **, u16, s32, s32, s32, s32, u8);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DCB14_ovl1 */
void func_800DCB14_ovl1();
#endif

/* func_8011A250_ovl3 - name: drawResultScreen(gfx)
 *
 * Draws the result of a match (inferred from its texts): "RESULT", the wrestler's name (func_8000A830 of
 * D_800A4038's +0x2 and D_800A8958's +0x3) and picture (func_8000AB9C + 0x45B3), the time from D_800A8458 (+0x68 in
 * seconds, as minutes and seconds, and +0x6A), D_8015829C beside "Marks", the four bytes at D_800A1974 +0x2458 to
 * +0x245B beside "Pin Fall", "Submit", "TKO" and "LOSE", and a last number (D_80158160, scaled by D_8015A0B4's +0x4C
 * while that is above 0) beside picture 0x1D9.
 *
 * Worth knowing:
 *   - A number below 10 is drawn from the texts at D_8014A6C0 (three bytes each, inferred: two digits); any other
 *     key that is not a text's address is drawn by func_800DCB14_ovl1 as a number.
 *   - The C's local names for the four bytes (marks, pins, submits, kos) are one off from the labels they stand
 *     beside (+0x2458, "marks", is drawn beside "Pin Fall"); the labels decide.
 */
#ifdef TARGET_PC
/* PC: func_800DCB14_ovl1 takes a MenuKey (port_decls.h): a text by its address through menu_key_text, or a number,
 * which it draws as digits. text holds either, as the N64's s32 does. */
void func_8011A250_ovl3(Gfx **arg0) {
    Gfx *g;
    u16 id;
    s8 costume;
    s16 time;
    s32 min;
    s32 sec;
    s32 frac;
    s32 marks;
    s32 pins;
    s32 submits;
    s32 kos;
    MenuKey text;
    u16 pic;

    g = *arg0;
    GW(g++, 0xE200001C, 0x504240);
    GW(g++, 0xFC5196A3, 0x112CFE7F);
    GW(g++, 0xFA000000, 0xFF);
    func_800DCB14_ovl1(&g, menu_key_text("RESULT"), 0x82, 0x4B, 0xFF, 0x8030, 0x5A, 0x12);
    id = (u16)D_800A4038[0];
    costume = (s8)D_800A8958[0];
    time = D_800A8458.unk68;
    min = (s16)(time / 60);
    sec = (s16)(time % 60);
    frac = D_800A8458.unk6A;
    marks = D_800A3DC0[0].unk3[9];
    pins = D_800A3DC0[0].unk3[10];
    submits = D_800A3DC0[0].unk3[11];
    kos = D_800A3DC0[0].unk3[12];
    func_800DCB14_ovl1(&g, menu_key_text(func_8000A830(id, costume)), 0x8C, 0x6E, 0xFF, 0x8030, 0x8C, 0x12);
    pic = func_8000AB9C(id, costume) + 0x45B3;
    func_80114294_ovl3(&g, pic, 0x69, 0x8C, 0xA5, 0xB4, 0xFF);
    func_800DCB14_ovl1(&g, menu_key_text("Time"), 0xFA, 0x50, 0xFF, 0x30, 0x3C, 0xF);
    if (min < 10) {
        text = menu_key_text(D_8014A6C0[min]);
    } else {
        text = min;
    }
    func_800DCB14_ovl1(&g, text, 0x140, 0x50, 0xFF, 0x30, 0x1E, 0xF);
    func_800DCB14_ovl1(&g, menu_key_text(":"), 0x14F, 0x50, 0xFF, 0x30, 0x14, 0xF);
    if (sec < 10) {
        text = menu_key_text(D_8014A6C0[sec]);
    } else {
        text = sec;
    }
    func_800DCB14_ovl1(&g, text, 0x15E, 0x50, 0xFF, 0x30, 0x1E, 0xF);
    func_800DCB14_ovl1(&g, menu_key_text(":"), 0x16D, 0x50, 0xFF, 0x30, 0x14, 0xF);
    if (frac < 10) {
        text = menu_key_text(D_8014A6C0[frac]);
    } else {
        text = frac;
    }
    func_800DCB14_ovl1(&g, text, 0x17C, 0x50, 0xFF, 0x30, 0x1E, 0xF);
    func_800DCB14_ovl1(&g, menu_key_text("Marks"), 0xFA, 0x5F, 0xFF, 0x30, 0x3C, 0xF);
    text = D_8015829C;
    func_800DCB14_ovl1(&g, text, 0x15E, 0x5F, 0xFF, 0x30, 0x3C, 0xF);
    func_800DCB14_ovl1(&g, menu_key_text("Pin Fall"), 0xFA, 0x6E, 0xFF, 0x30, 0x3C, 0xF);
    func_800DCB14_ovl1(&g, marks, 0x15E, 0x6E, 0xFF, 0x30, 0x3C, 0xF);
    func_800DCB14_ovl1(&g, menu_key_text("Submit"), 0xFA, 0x7D, 0xFF, 0x30, 0x3C, 0xF);
    func_800DCB14_ovl1(&g, pins, 0x15E, 0x7D, 0xFF, 0x30, 0x3C, 0xF);
    /* the ROM gives this string 8 bytes: at least one more zero behind it */
    func_800DCB14_ovl1(&g, menu_key_text("TKO\0"), 0xFA, 0x8C, 0xFF, 0x30, 0x3C, 0xF);
    func_800DCB14_ovl1(&g, submits, 0x15E, 0x8C, 0xFF, 0x30, 0x3C, 0xF);
    func_800DCB14_ovl1(&g, menu_key_text("LOSE"), 0xFA, 0x9B, 0xFF, 0x30, 0x3C, 0xF);
    func_800DCB14_ovl1(&g, kos, 0x15E, 0x9B, 0xFF, 0x30, 0x3C, 0xF);
    func_80114294_ovl3(&g, 0x1D9, 0xDC, 0xA0, 0x116, 0xBE, 0xFF);
    if (D_8015A0B4->unk4C > 0) {
        text = D_80158160 / 60 * (0x3D - D_8015A0B4->unk4C);
    } else {
        text = D_80158160;
    }
    func_800DCB14_ovl1(&g, text, 0x15E, 0xAF, 0xFF, 0x30, 0x3C, 0xF);
    *arg0 = g;
}
#else
void func_8011A250_ovl3(Gfx **arg0) {
    Gfx *g;
    u16 id;
    s8 costume;
    s16 time;
    s32 min;
    s32 sec;
    s32 frac;
    s32 marks;
    s32 pins;
    s32 submits;
    s32 kos;
    s32 text;
    u16 pic;

    g = *arg0;
    GW(g++, 0xE200001C, 0x504240);
    GW(g++, 0xFC5196A3, 0x112CFE7F);
    GW(g++, 0xFA000000, 0xFF);
    func_800DCB14_ovl1(&g, "RESULT", 0x82, 0x4B, 0xFF, 0x8030, 0x5A, 0x12);
    id = D_800A4038.unk2;
    costume = D_800A8958.unk3;
    time = D_800A8458.unk68;
    min = (s16)(time / 60);
    sec = (s16)(time % 60);
    frac = D_800A8458.unk6A;
    marks = D_800A1974.unk2458;
    pins = D_800A1974.unk2459;
    submits = D_800A1974.unk245A;
    kos = D_800A1974.unk245B;
    func_800DCB14_ovl1(&g, func_8000A830(id, costume), 0x8C, 0x6E, 0xFF, 0x8030, 0x8C, 0x12);
    pic = func_8000AB9C(id, costume) + 0x45B3;
    func_80114294_ovl3(&g, pic, 0x69, 0x8C, 0xA5, 0xB4, 0xFF);
    func_800DCB14_ovl1(&g, "Time", 0xFA, 0x50, 0xFF, 0x30, 0x3C, 0xF);
    if (min < 10) {
        text = (s32)D_8014A6C0[min];
    } else {
        text = min;
    }
    func_800DCB14_ovl1(&g, text, 0x140, 0x50, 0xFF, 0x30, 0x1E, 0xF);
    func_800DCB14_ovl1(&g, ":", 0x14F, 0x50, 0xFF, 0x30, 0x14, 0xF);
    if (sec < 10) {
        text = (s32)D_8014A6C0[sec];
    } else {
        text = sec;
    }
    func_800DCB14_ovl1(&g, text, 0x15E, 0x50, 0xFF, 0x30, 0x1E, 0xF);
    func_800DCB14_ovl1(&g, ":", 0x16D, 0x50, 0xFF, 0x30, 0x14, 0xF);
    if (frac < 10) {
        text = (s32)D_8014A6C0[frac];
    } else {
        text = frac;
    }
    func_800DCB14_ovl1(&g, text, 0x17C, 0x50, 0xFF, 0x30, 0x1E, 0xF);
    func_800DCB14_ovl1(&g, "Marks", 0xFA, 0x5F, 0xFF, 0x30, 0x3C, 0xF);
    text = D_8015829C;
    func_800DCB14_ovl1(&g, text, 0x15E, 0x5F, 0xFF, 0x30, 0x3C, 0xF);
    func_800DCB14_ovl1(&g, "Pin Fall", 0xFA, 0x6E, 0xFF, 0x30, 0x3C, 0xF);
    func_800DCB14_ovl1(&g, marks, 0x15E, 0x6E, 0xFF, 0x30, 0x3C, 0xF);
    func_800DCB14_ovl1(&g, "Submit", 0xFA, 0x7D, 0xFF, 0x30, 0x3C, 0xF);
    func_800DCB14_ovl1(&g, pins, 0x15E, 0x7D, 0xFF, 0x30, 0x3C, 0xF);
    /* the ROM gives this string 8 bytes: at least one more zero behind it */
    func_800DCB14_ovl1(&g, "TKO\0", 0xFA, 0x8C, 0xFF, 0x30, 0x3C, 0xF);
    func_800DCB14_ovl1(&g, submits, 0x15E, 0x8C, 0xFF, 0x30, 0x3C, 0xF);
    func_800DCB14_ovl1(&g, "LOSE", 0xFA, 0x9B, 0xFF, 0x30, 0x3C, 0xF);
    func_800DCB14_ovl1(&g, kos, 0x15E, 0x9B, 0xFF, 0x30, 0x3C, 0xF);
    func_80114294_ovl3(&g, 0x1D9, 0xDC, 0xA0, 0x116, 0xBE, 0xFF);
    if (D_8015A0B4->unk4C > 0) {
        text = D_80158160 / 60 * (0x3D - D_8015A0B4->unk4C);
    } else {
        text = D_80158160;
    }
    func_800DCB14_ovl1(&g, text, 0x15E, 0xAF, 0xFF, 0x30, 0x3C, 0xF);
    *arg0 = g;
}
#endif
