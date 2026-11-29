#include "common.h"

typedef struct { s16 v; u8 flag; u8 pad; } E4;
s32 func_800FAFDC(s32 n, s32 *a, s32 *b, E4 *e) {
    volatile s32 pad[2];
    s32 i = 0;
    s32 cnt = 0;
    if (n > 0) {
        do {
            if (e->flag & 1) {
                cnt++;
                *a++ = e->v;
            } else {
                *b++ = e->v;
            }
            i++;
            e++;
        } while (i < n);
    }
    return cnt;
}
