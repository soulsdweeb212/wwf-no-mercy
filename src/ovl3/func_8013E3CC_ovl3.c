#include "common.h"

typedef struct {
    s32 col;
    s32 row;
    s32 unk8;
    s32 pos;
} Cur;

extern Cur D_801582A0;
s32 func_8011357C_ovl3(s32);

/* moves the cursor to the key of a character: 6 rows of 5 to a page, pages side by side */
void func_8013E3CC_ovl3(s32 arg0) {
    s32 n = func_8011357C_ovl3(arg0) - 1;

    if (n >= 0x25) {
        n += 2;
    } else if (n >= 0x24) {
        n++;
    }
    D_801582A0.col = n % 5 + n / 30 * 5;
    D_801582A0.row = n / 5 - n / 30 * 6;
}
