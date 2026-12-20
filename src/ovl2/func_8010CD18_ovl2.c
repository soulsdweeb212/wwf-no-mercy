#include "common.h"

typedef struct {
    s16 unk0;
    u16 unk2;
    u16 unk4;
} Unk80125988;

extern s32 D_80097EC0;
extern u8 D_80097FBE[];
extern u8 D_8009FDF1;
extern s32 D_800A10D4;
extern s32 D_800A10EC;
extern s32 D_800A4038[];
extern s32 D_800A6028[];
extern s32 D_800A93C4;
extern s16 D_80125988[];
extern s16 D_80133C40;
extern s16 D_80133C88;
extern s16 D_80133C9E;

/* func_8010CD18_ovl2 - name: pickWinnerScreen()
 *
 * Picks the first screen when overlay 2 starts after a match (startOpening, func_80106804_ovl2, in mode 0x18): 0x2D
 * when the winner's slot k (bit 1, 2, 4 or 8 of the result bits D_800A10EC gives slot 0, 1, 2 or 4) is not played by
 * the computer (D_800A6028[k] is not 0) and his id D_800A4038[k] is one of the six of D_80125988 (rows of three
 * s16: the wrestler, then two numbers that go into D_80133C40 and D_80133C88). It then also keeps k in D_800A93C4,
 * clears D_800A10D4, and keeps byte 6 of slot k's row at run record +0xF8 (D_80097FBE[k * 8]) in D_80133C9E.
 * Returns 0 otherwise: also when D_80097EC0 has bit 0x4000 or 0x10000 set, when D_8009FDF1 is 10 or more, or when
 * no result bit is set.
 *
 * Worth knowing:
 *   - Bit 8 gives slot 4, past the four slots: D_800A6028[4] and D_800A4038[4] are then the words after the four.
 *   - runSceneScreen (func_8010E648_ovl2) shows the winner on screen 0x2D from what this function keeps.
 *   - That the bits name winners is inferred, as for findWinnerSlot (func_80109AB8_ovl2).
 */
s32 func_8010CD18_ovl2(void) {
    s32 k;
    s32 i;

    if (D_80097EC0 & 0x14000) {
        return 0;
    }
    if (D_8009FDF1 >= 10) {
        return 0;
    }
    if (D_800A10EC & 1) {
        k = 0;
    } else if (D_800A10EC & 2) {
        k = 1;
    } else if (D_800A10EC & 4) {
        k = 2;
    } else if (D_800A10EC & 8) {
        k = 4;
    } else {
        return 0;
    }
    if (D_800A6028[k] != 0) {
        for (i = 0; i < 6; i++) {
            if (D_80125988[i * 3] == D_800A4038[k]) {
                break;
            }
        }
        if (i < 6) {
            D_800A93C4 = k;
            D_800A10D4 = 0;
            D_80133C40 = D_80125988[i * 3 + 1];
            D_80133C88 = D_80125988[i * 3 + 2];
            D_80133C9E = D_80097FBE[k * 8];
            return 0x2D;
        }
    }
    return 0;
}
