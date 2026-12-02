#include "common.h"

extern u8 D_80043630[];
extern u8 D_80043638[];
typedef struct { u8 p0[8]; u8 a[8]; s32 magic; u8 p1[4]; u8 b[8]; } H;
s32 func_80004368(H *h) {
    s32 r = 0;
    u32 i;
    /* goto kept: as if/else (either arm order) cross-jumping keeps the other copy of r = -1, not the one in the loop */
    if (h->magic != 0x80721) goto fail;
    for (i = 0; i < 8; i++) {
        if (h->a[i] != D_80043630[i]) {
            r = -1;
            break;
        }
        if (h->b[i] != D_80043638[i]) {
fail:
            r = -1;
            break;
        }
    }
    return r;
}
