#include "common.h"

typedef struct { f32 x, y, z; } Vec;
#ifdef TARGET_PC
/* PC: the record has room for 8 points, and cnt is up to 8. A sanitizer build stops at an index behind pts[5]. */
typedef struct { u8 pad0; s8 cnt; u8 pad2[0x2A]; Vec pts[8]; } Rec;
_Static_assert(sizeof(Rec) == 0x8C, "a record");
#else
typedef struct { u8 pad0; s8 cnt; u8 pad2[0x2A]; Vec pts[5]; u8 pad[0x8C - 0x2C - 0x3C]; } Rec;
#endif
extern Rec D_800A9C70[];
extern f64 D_80151E60;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EA74 */
f32 func_8012EA74(void *, void *);
#endif
f32 func_80142730(u8 *arg0, s32 arg1, f32 *arg2) {
    Vec mn, mx, cur;
    f32 best, lo, bestmax, d;
    f64 k;
    s32 i;
    best = 1000.0f;
    bestmax = 0.0f;
    lo = best;
    for (i = 0; i < D_800A9C70[arg1].cnt; i++) {
        cur.x = -D_800A9C70[arg1].pts[i].x;
        cur.y = D_800A9C70[arg1].pts[i].y;
        cur.z = D_800A9C70[arg1].pts[i].z;
        d = func_8012EA74(arg0 + 0x120, &cur);
        if (d < lo) { lo = d; mn = cur; }
        if (bestmax < d) { bestmax = d; mx = cur; }
        if (cur.y < best) best = cur.y;
    }
    k = D_80151E60;
    arg2[0] = (mn.x + mx.x) * k;
    arg2[1] = best;
    arg2[2] = (mn.z + mx.z) * k;
    return func_8012EA74(&mn, &mx) * k;
}
