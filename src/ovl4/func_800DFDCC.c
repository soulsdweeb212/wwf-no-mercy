#include "common.h"

typedef struct { u32 *p; u8 pad[0xD8]; } E;
extern E D_8015467C[];
extern E D_80155B64[];
extern E D_80155704[];

void func_800DFDCC(void) {
    u32 i;
    for (i = 0; i < 4; i++) {
        *D_8015467C[i].p &= ~0x80;
        *D_80155B64[i].p &= ~0x80;
        *D_80155704[i].p &= ~0x80;
    }
}
