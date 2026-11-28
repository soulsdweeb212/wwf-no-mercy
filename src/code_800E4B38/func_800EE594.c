#include "common.h"

typedef struct { s16 f; u8 pad[0x356]; } E;
extern E D_80159A30[];

u16 func_800EE594(void) {
    s32 r = 0;
    s32 m = 1;
    s32 i;
    for (i = 0; i < 4; i++) {
        if (D_80159A30[i].f != -1) {
            r |= m;
        }
        m <<= 1;
    }
    return r;
}
