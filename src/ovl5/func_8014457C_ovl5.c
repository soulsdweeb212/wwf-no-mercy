#include "common.h"

typedef struct {
    s32 row;
    s32 col;
} Pos;

extern u8 D_80147C00[7][0x11];

Pos func_8014457C_ovl5(u8 arg0) {
    Pos r;
    u8 *p;

    for (r.row = 0; r.row < 7; r.row++) {
        for (p = D_80147C00[r.row]; *p != 0; p++) {
            if (*p == arg0) {
                r.col = p - D_80147C00[r.row];
                return r;
            }
        }
    }
    r.row = 0;
    r.col = 0;
    return r;
}
