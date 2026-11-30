#include "common.h"

typedef struct {
    s32 left, right;
} Margin;

extern Margin D_8016D0D0[7][16];
extern u8 D_80147C00[7][17];

/* Gives all the digits the same margins. */
void func_80144E40_ovl5(void) {
    s32 left = 0x10;
    s32 right = 0x10;
    Margin *m;
    s32 i, j;

    m = D_8016D0D0[0];
    for (i = 0; i < 7; i++) {
        for (j = 0; j < 16; j++) {
            u8 c = D_80147C00[i][j];
            if (c >= '0' && c <= '9') {
                if (m->left < left) {
                    left = m->left;
                }
                if (m->right < right) {
                    right = m->right;
                }
            }
            m++;
        }
    }
    m = D_8016D0D0[0];
    for (i = 0; i < 7; i++) {
        for (j = 0; j < 16; j++) {
            u8 c = D_80147C00[i][j];
            if (c >= '0' && c <= '9') {
                m->left = left;
                m->right = right;
            }
            m++;
        }
    }
}
