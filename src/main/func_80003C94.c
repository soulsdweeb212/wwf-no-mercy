#include "common.h"

typedef struct { s32 a, b, c, d; } V;
extern void func_80003BD0(V *, u16);
extern void *func_800007D4(s32);
extern void func_8000062C(s32, void *, s32);
extern void func_80003D64(void *, s32);
extern void func_8000093C(void *);

/* func_80003C94: loads the resource arg1 into RAM at arg2 and returns its descriptor (func_80003BD0). Suggested name:
 * loadResource(id, dst).
 * A compressed resource is read whole into a heap block, unpacked into arg2 (func_80003D64) and the block freed; when
 * the heap has no room for it, nothing is loaded and the descriptor returned is all zeros. Any other resource is read
 * straight to arg2 (func_8000062C, c bytes). arg2 must have room for the unpacked size c; the function does not check.
 * The 16-byte descriptor is returned by value: under the o32 ABI the caller passes the address of the result in a0,
 * so the id travels in a1 and the destination in a2. That is why many callers declare the function as
 * func_80003C94(void *, int, void *) and pass a 16-byte buffer first.
 * 35 functions call it: 19 in main and the rest in overlays 1, 2, 4 and 5. */
V func_80003C94(u16 arg1, s32 arg2) {
    V v;
    void *p;
    func_80003BD0(&v, arg1);
    if (v.d > 0) {
        p = func_800007D4(v.d);
        if (p != 0) {
            func_8000062C(v.a, p, v.d);
            func_80003D64(p, arg2);
            func_8000093C(p);
        } else {
            v.a = 0; v.b = 0; v.c = 0; v.d = 0;
        }
    } else {
        func_8000062C(v.a, (void *)arg2, v.c);
    }
    return v;
}
