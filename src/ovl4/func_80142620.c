#include "common.h"

void func_80140000(s32);
typedef struct { s32 a, b, c, d; u8 pad[0x10]; s16 h; u8 pad2[0x92]; } E;
typedef struct { u8 f[0x8C]; } F;
extern F D_800A9C70[];
extern E D_8016AE10[];

void func_80142620(void) {
    s32 i;
    E *e;
    for (i = 0; i < 7; i++) {
        e = &D_8016AE10[i];
        if ((u32)(e->b - 0x1F) < 2 && D_800A9C70[i].f[0] == 1) {
            e->a = -1;
            e->b = -1;
            e->c = -1;
            e->d = -1;
            e->h = 0;
        }
        func_80140000(i);
    }
}
