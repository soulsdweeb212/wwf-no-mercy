#include "common.h"

extern s32 D_8016D8A4;
extern s32 D_8016D8D4;
extern s32 D_8016D8D8;
extern s32 D_8016D8E0;

/* The row object (0 .. rows - 1) that shows the current entry. */
s32 func_801467F8_ovl5(void) {
    s32 row = D_8016D8D4 - D_8016D8D8;
    s32 n = D_8016D8A4 - D_8016D8E0;

    if (row < n + 1) {
        row += D_8016D8E0;
    } else {
        row -= n + 1;
    }
    return row;
}
