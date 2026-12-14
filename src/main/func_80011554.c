#include "common.h"

typedef struct V {
    s16 x;
    s16 y;
    s16 z;
    char pad6[0xA];
} V;
#ifdef TARGET_PC
typedef SceneNode M; /* PC: port.h's record, whose addresses take 8 bytes each */
#else
typedef struct M {
    char pad0[0xC];
    V *unkC;
    char pad10[0xB];
    s8 unk1B;
} M;
#endif
extern f64 D_80055BC8;
f32 func_80040280(s64);

void func_80011554(M *m, f32 *sum, f32 *hi, f32 *lo) {
    u32 n;
    u32 i;
    V *base;
    s64 sx, sy, sz;
    s64 minx, miny;
    s64 maxx, maxy;
    s64 maxz;
    s64 minz;
    f32 f;

    n = m->unk1B;
    sx = 0;
    sy = 0;
    sz = 0;
#ifdef TARGET_PC
    base = m->vtx;
#else
    base = m->unkC;
#endif
    if (n != 0) {
        minx = base[0].x;
        maxx = minx;
        miny = base[0].y;
        maxy = miny;
        minz = base[0].z;
        maxz = minz;
        for (i = 0; i < n; i++) {
            sx += base[i].x;
            sy += base[i].y;
            sz += base[i].z;
            if (maxx < base[i].x) {
                maxx = base[i].x;
            }
            if (base[i].x < minx) {
                minx = base[i].x;
            }
            if (maxy < base[i].y) {
                maxy = base[i].y;
            }
            if (base[i].y < miny) {
                miny = base[i].y;
            }
            if (maxy < base[i].z) {
                maxz = base[i].z;
            }
            if (base[i].z < miny) {
                minz = base[i].z;
            }
        }
        f = D_80055BC8 / n;
        sum[0] = func_80040280(sx) * f;
        sum[1] = func_80040280(sy) * f;
        sum[2] = func_80040280(sz) * f;
        hi[0] = func_80040280(maxx);
        hi[1] = func_80040280(maxy);
        hi[2] = func_80040280(maxz);
        lo[0] = func_80040280(minx);
        lo[1] = func_80040280(miny);
        lo[2] = func_80040280(minz);
    }
}
