#include "common.h"

typedef struct {
    u8 pad0[4];
    u8 unk4[4][9];
} Unk800A875C;

extern Unk800A875C D_800A875C;
extern u16 D_8015B8A0[][16];

void func_80134314_ovl3(s32 arg0) {
    u16 *p = D_8015B8A0[arg0];
    u8 unused[0x10]; /* in the ROM's frame, never used */
    s32 i;

    for (i = 0; i < 10; i++, p++) {
        *p = i << 4;
        if (i >= 2) {
            *p |= D_800A875C.unk4[arg0][i - 2];
        }
    }
}
