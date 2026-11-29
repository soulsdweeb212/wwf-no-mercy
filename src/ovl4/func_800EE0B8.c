#include "common.h"

typedef struct { s16 f; u8 pad[0x356]; } E;
typedef struct { s32 f; u8 pad[0x354]; } G;
extern E D_80159A30[];
extern G D_801599A4[];
extern G D_801599A8[];

s32 func_800EE0B8(void) {
    s32 i;
    s32 v;
    for (i = 0; i < 4; i++) {
        if (D_80159A30[i].f != -1) {
            v = D_801599A4[i].f;
            if (v == 0xD0) return 1;
            if (v == 0xBE && D_801599A8[i].f == 0) return 1;
        }
    }
    return 0;
}
