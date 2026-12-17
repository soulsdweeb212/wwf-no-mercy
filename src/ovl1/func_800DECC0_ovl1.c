#include "common.h"

typedef struct {
    s16 v;
    s16 t;
} Key;

void bzero(void *, s32);

/* func_800DECC0_ovl1 - name: splineSecondDerivatives(keys, count, out)
 *
 * Works out the second derivatives of the natural cubic spline through count keys (each a value and a time, the
 * time's low bit left out), into out as doubles (0x100 bytes, cleared first). The ends get 0.
 *
 * Terms:
 *   key   a 16-bit value and a 16-bit time.
 *
 * Worth knowing:
 *   - Its one caller is func_800E1DA8_ovl1 (inferred: the camera paths' tracks).
 *   - The address sum and the do { } while (0) in its C only steer the compiler's choice of registers.
 */
void func_800DECC0_ovl1(Key *arg0, s32 arg1, f64 *arg2) {
    s32 h[34];
    f64 d[33];
    s32 m;
    s32 i;
    f32 t;
#ifndef TARGET_PC /* on PC, the address needs no s32 sum (below) */
    s32 addr;
#endif

    bzero(arg2, 0x100);
    m = arg1 - 1;
    arg2[0] = 0.0;
    arg2[m - 1] = 0.0;
    for (i = 0; i < m - 1; i++) {
        h[i] = (arg0[i + 1].t & 0xFFFE) - (arg0[i].t & 0xFFFE);
        d[i + 1] = (f32)(arg0[i + 1].v - arg0[i].v) / (f32)h[i];
    }
    arg2[1] = (d[2] - d[1]) - h[0] * arg2[0];
    d[1] = ((arg0[2].t & 0xFFFE) - (arg0[0].t & 0xFFFE)) * 2;
    for (i = 1; i < m - 2; i++) {
        t = h[i] / d[i];
        arg2[i + 1] = (d[i + 2] - d[i + 1]) - arg2[i] * t;
        d[i + 1] = ((arg0[i + 2].t & 0xFFFE) - (arg0[i].t & 0xFFFE)) * 2 - h[i] * t;
    }
    arg2[m - 2] = arg2[m - 2] - h[m - 2] * arg2[m - 1];
    i = m - 2;
    if (i > 0) {
#ifdef TARGET_PC
        /* PC: arg2 moves to its entry i. The N64 C forms that address as an s32 sum, which steers its compiler's
         * choice of registers; a pointer does not fit an s32 on the PC. */
        arg2 = arg2 + i;
#else
        addr = i * 8 + (s32)arg2;
        arg2 = (f64 *)addr;
#endif
        do {
            arg2[0] = (arg2[0] - h[i] * arg2[1]) / d[i];
            i--;
do { arg2--; } while (0);
        } while (i > 0);
    }
}
