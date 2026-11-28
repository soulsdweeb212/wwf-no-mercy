#include "common.h"

typedef struct { s32 a; u16 b; u8 pad[6]; u8 c[4]; u8 d[16]; } Ent;
typedef struct { s32 flags; s32 f4; s32 f8; u8 pad[0x44]; s32 cnt; u8 pad2[8]; s32 base; } Ctx;
s32 __osPfsGetStatus(s32, s32);
s32 __osCheckId(Ctx *);
s32 __osContRamRead(s32, s32, s32, Ent *);

s32 func_8003A850(Ctx *ctx, u16 id, s32 key, u8 *mac, u8 *ip, s32 *out) {
    Ent e;
    s32 ret;
    s32 i, j;
    s32 diff;

    if (!(ctx->flags & 1)) return 5;
    ret = __osCheckId(ctx);
    if (ret != 0) return ret;
    for (i = 0; i < ctx->cnt; i++) {
        ret = __osContRamRead(ctx->f4, ctx->f8, (u16)(ctx->base + i), &e);
        if (ret != 0) return ret;
        ret = __osPfsGetStatus(ctx->f4, ctx->f8);
        if (ret != 0) return ret;
        if (e.b == id && e.a == key) {
            diff = 0;
            if (mac != NULL) {
                for (j = 0; j < 16; j++) {
                    if (e.d[j] != mac[j]) {
                        diff = 1;
                        break;
                    }
                }
            }
            if (ip != NULL && diff == 0) {
                for (j = 0; j < 4; j++) {
                    if (e.c[j] != ip[j]) {
                        diff = 1;
                        break;
                    }
                }
            }
            if (diff == 0) {
                *out = i;
                return ret;
            }
        }
    }
    *out = -1;
    return 5;
}
