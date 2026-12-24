#include "common.h"

s32 func_80036110(void);
s32 func_80111EF4_ovl2(u8, u8 *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares D_8012EB60, whose second byte D_8012EB61 is */
extern u8 D_8012EB61[0x14D];
#endif

/* func_80111F74_ovl2 - name: scrollLetters(out, frame, start)
 *
 * Writes 0x13 letters of the scrolling names (D_8012EB61, 0x14D bytes, read round from the end to the start) into
 * out, from index start on, and ends them with 0. A letter is turned by a random 1 to 24 places in the alphabet
 * (func_80111EF4_ovl2) while frame less its place in its word is below 0x20, so each word settles letter by letter
 * from its first letter on; the place is counted back from start to the 0 before the word, and starts again after
 * each word's end.
 *
 * Worth knowing:
 *   - The names end 2 bytes before 0x14D: the last two letters read are the first two bytes of the palette at
 *     0x8012ECAC (func_80116F40_ovl2 loads it as D_12ECAC), which follows the names in memory; they are shown as
 *     they are.
 *   - func_8011209C_ovl2 passes starts past 0x14D; the count back to the word's start does not wrap, so for those it
 *     reads on through the palette and overlay 2's data behind it (texts, the address table D_8012ED20).
 */
#ifdef TARGET_PC
/* PC: the N64 names the scrolling names from their second byte, D_8012EB61, and runs its index from -1 to 0x14C,
 * coming back to 0 at 0x14D (SCROLL_LENGTH). The names, D_8012EB60 (port_decls.h), end at index 0x14A; indexes
 * 0x14B and 0x14C are the first two bytes of the palette D_8012ECAC, which follows the names in the N64's memory. On
 * the PC the palette is a variable of its own, so scrollByte() reads those two bytes there (a palette keeps the N64's
 * byte order, so they are the same bytes).
 * The only caller, func_8011209C_ovl2, also passes starts past 0x14D (up to 0x14D + 0x13 * 11 when its +0xEC is 0).
 * The first loop below does not wrap: the N64 counts back from such a start through the palette and the overlay's
 * data behind it (texts, the address table D_8012ED20 and the text D_8012ED5C, up to 0x8012ED7E) to the first 0, and
 * the count decides how many letters draw a random number. The PC keeps that data in other variables, and
 * D_8012ED20 holds PC addresses there, so scrollByte() reads the bytes past the palette from overlay 2's data in the
 * ROM: the N64 loads them from there and nothing writes to them, so they are the bytes the N64 counts through. */
#define SCROLL_LENGTH 0x14D        /* the N64's sizeof(D_8012EB61) */
#define SCROLL_NAMES 0x8012EB60u   /* D_8012EB60's N64 address */
#define OVL2_VRAM 0x80106760u      /* where the N64 loads overlay 2 (splat.yaml) */
#define OVL2_ROM 0x81210u          /* where overlay 2 starts in the ROM */

static u8 scrollByte(s32 index) {
    s32 place = index + 1; /* D_8012EB61[index] is D_8012EB60[index + 1] */
    s32 namesBytes = (s32)sizeof(D_8012EB60);
    s32 paletteBytes = (s32)sizeof(D_8012ECAC);
    u8 dataByte;

    if (place < namesBytes) {
        return D_8012EB60[place];
    }
    if (place < namesBytes + paletteBytes) {
        return ((u8 *)D_8012ECAC)[place - namesBytes];
    }
    port_rom_read(&dataByte, OVL2_ROM + (SCROLL_NAMES + (u32)place - OVL2_VRAM), 1);
    return dataByte;
}

void func_80111F74_ovl2(u8 *out, s32 frame, s32 start) {
    s32 count = 0; /* letters since the last 0 before the current one */
    s32 i;
    s32 turn;      /* how far func_80111EF4_ovl2 turns the letter in the alphabet; 0: not at all */

    while (scrollByte(start - count - 1) != 0) {
        count++;
    }
    for (i = 0; i < 0x13; i++, start++) {
        if (start >= SCROLL_LENGTH) {
            start -= SCROLL_LENGTH;
        }
        if (frame - count < 0x20) {
            turn = func_80036110() % 24 + 1;
        } else {
            turn = 0;
        }
        count++;
        if (func_80111EF4_ovl2(scrollByte(start), &out[i], turn) != 0) {
            count = 0;
        }
    }
    out[i] = 0;
}
#else
void func_80111F74_ovl2(u8 *arg0, s32 arg1, s32 arg2) {
    u8 *tab = D_8012EB61;
    s32 c = 0;
    s32 i;
    s32 r;

    while (tab[arg2 - c - 1] != 0) {
        c++;
    }
    for (i = 0; i < 0x13; i++, arg2++) {
        if (arg2 >= sizeof(D_8012EB61)) {
            arg2 -= sizeof(D_8012EB61);
        }
        if (arg1 - c < 0x20) {
            r = func_80036110() % 24 + 1;
        } else {
            r = 0;
        }
        c++;
        if (func_80111EF4_ovl2(tab[arg2], &arg0[i], r) != 0) {
            c = 0;
        }
    }
    arg0[i] = 0;
}
#endif
