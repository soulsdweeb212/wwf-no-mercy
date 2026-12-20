#include "common.h"

s32 func_80036110(void);
s32 func_80111EF4_ovl2(u8, u8 *, s32);
extern u8 D_8012EB61[0x14D];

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
