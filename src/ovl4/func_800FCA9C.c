#include "common.h"

typedef struct { s16 f; u8 pad[0x356]; } E;
typedef struct { u16 f; u8 pad[0x356]; } G;
extern E D_80159A2E[];
extern G D_80159A12[];

s32 func_800FCA9C(void) {
    s32 r = 0;
    s32 i;
    u32 t;
    for (i = 0; i < 4; i++) {
        if (D_80159A2E[i].f >= 0) {
            t = D_80159A12[i].f;
            if (t & 8) {
                if (t & 1) {
                    r |= 1 << i;
                }
            }
        }
    }
    return r > 0;
}
