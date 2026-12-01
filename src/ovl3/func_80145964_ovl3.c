#include "common.h"

typedef struct {
    u8 pad0[0x112];
    s16 unk112;
} Game;

typedef struct {
    s32 col[4];
} Row;

extern Game D_800A9478;
void func_8014590C_ovl3(Row *, Row *);

/* sorts the rows by column arg0, highest first */
void func_80145964_ovl3(s32 arg0, Row *arg1) {
    s32 i;
    s32 j;
    Row *a;
    Row *b;

    for (i = 0; i < D_800A9478.unk112 - 1; i++) {
        for (j = i; j < D_800A9478.unk112; j++) {
            a = &arg1[i];
            b = &arg1[j];
            if (a->col[arg0] < b->col[arg0]) {
                func_8014590C_ovl3(a, b);
            }
        }
    }
}
