#include "common.h"

typedef struct { u8 pad[0x20]; s32 f20; u8 pad2[0x24]; s32 k; } P;
typedef struct { s16 pad[0x52]; s16 f; u8 pad2[0x2F0 - 0xA6]; u8 g; } Q;
extern P *D_8015A6F0;
extern Q *D_80159618;
extern s32 func_8012E040(s32);
s32 func_80104B2C(void) {
    P *p = D_8015A6F0;
    s32 r = 0;
    s32 k = p->k;
    if (k != 8) {
        if (k < 8) goto done;
        if (k >= 0x1B) goto done;
        if (k < 0x19) goto done;
    }
    if (func_8012E040(p->f20) != 0) {
        r = D_80159618->g - D_80159618->f;
        r = r & (~r >> 31);
    }
done:
    return r;
}
