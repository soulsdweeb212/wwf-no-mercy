#include "common.h"

typedef struct Vec3f_8012F050 { f32 x, y, z; } Vec3f;
typedef struct { s16 x, y, z; } Vec3s;
typedef struct Tri {
    Vec3s v[4];
    Vec3f n;
    char pad24[2];
    u16 unk26;
    u16 unk28;
    char pad2A[2];
    SLOT_OF(struct Tri) next;
} Tri;
extern f64 D_80151118;
f32 func_8012E0F0(f32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EA74 */
f32 func_8012EA74(Vec3f *, Vec3f *);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EC5C */
void *func_8012EC5C(Tri *, Vec3f *);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012ECA0 */
void func_8012ECA0(Vec3f *, Vec3f *, Vec3f *);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EE14 */
void func_8012EE14(Vec3f *, Vec3f *, Vec3f *);
#endif
void func_8012EE4C(Vec3f *, f32, Vec3f *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F000 */
f32 func_8012F000(void *, Vec3f *, Vec3f *);
#endif
s32 func_8012F328(Tri *, Vec3f *);

#ifdef TARGET_PC
s32 func_8012F050(void *arg0, void *arg1, void *arg2, void *outN, f32 *outD, s32 mode) {
    /* PC: port_decls.h declares the records void *, because each caller has types of its own for them. */
    Vec3f *a = arg0;
    Vec3f *b = arg1;
    Tri *src = arg2;
#else
s32 func_8012F050(Vec3f *a, Vec3f *b, Tri *src, Vec3f *outN, f32 *outD, s32 mode) {
#endif
    Vec3f sp10;
    Vec3f sp20;
    Vec3f sp30;
    Vec3f sp40;
    Tri t;
    f32 d1;
    f32 d2;
    f32 f;

    t = *src;
    switch (mode) {
    case 1:
        if (t.unk28 & 0x800) {
            t.v[1].y = t.v[2].y;
            t.v[0].y = t.v[3].y;
            t.v[2].y -= 0x3E8;
            t.v[3].y -= 0x3E8;
        }
        break;
    case 2:
        if (t.unk28 & 0x1000) {
            t.v[0].y += 0x3E8;
            t.v[1].y += 0x3E8;
        }
        break;
    case 3:
        if (!(src->unk26 & 1)) {
            t.v[0].y += 0x3E8;
            t.v[1].y += 0x3E8;
            t.v[2].y -= 0x3E8;
            t.v[3].y -= 0x3E8;
        }
        break;
    }
    d1 = func_8012F000(func_8012EC5C(&t, &sp40), &t.n, b);
    if (d1 <= 0.0) {
        d2 = func_8012F000(func_8012EC5C(&t, &sp40), &t.n, a);
        if (d2 >= 0.0) {
            f = func_8012E0F0(d1) + d2;
            if (f != 0.0) {
                f = d2 / f;
                func_8012ECA0(a, b, &sp30);
                func_8012EE4C(&sp30, f, &sp10);
                func_8012EE14(a, &sp10, &sp20);
                if (func_8012F328(&t, &sp20) != 0) {
                    if (outD != NULL) {
                        *outD = func_8012EA74(a, &sp20);
                    }
                    if (outN != NULL) {
                        func_8012EE4C(&t.n, func_8012E0F0(d1) * D_80151118, outN);
                    }
                    return 1;
                }
            }
            return 0;
        }
        return 0;
    }
    return 0;
}
