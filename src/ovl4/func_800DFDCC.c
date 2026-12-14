#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares the arrays whose fields these are */
typedef struct { u32 *p; u8 pad[0xD8]; } E;
extern E D_8015467C[];
extern E D_80155B64[];
extern E D_80155704[];
#endif

void func_800DFDCC(void) {
    u32 i;
    for (i = 0; i < 4; i++) {
#ifdef TARGET_PC
        D_80154668[i].work->key &= ~0x80;
        D_80155B50[i].work->key &= ~0x80;
        D_801556F0[i].work->key &= ~0x80;
#else
        *D_8015467C[i].p &= ~0x80;
        *D_80155B64[i].p &= ~0x80;
        *D_80155704[i].p &= ~0x80;
#endif
    }
}
