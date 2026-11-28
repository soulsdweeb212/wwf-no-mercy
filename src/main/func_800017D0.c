#include "common.h"

typedef struct { u8 pad0[0xC]; s16 *p; u8 pad10[0xB]; s8 n; } In;
typedef struct { u8 pad0[4]; In *in; u8 pad8[4]; f32 x, y, z; } S;

void func_800017D0(S *arg0) {
    f32 x, y, z, k;
    s16 *p;
    u32 i, n;
    p = arg0->in->p;
    if (p != NULL) {
        x = 0.0f; y = 0.0f; z = 0.0f;
        n = arg0->in->n;
        if (n != 0) {
            for (i = 0; i < n; i++) {
                x += p[0];
                y += p[1];
                z += p[2];
                p += 8;
            }
            k = 1.0 / n;
            x *= k; y *= k; z *= k;
        }
        arg0->x = x; arg0->y = y; arg0->z = z;
    }
}
