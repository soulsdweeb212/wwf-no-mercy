#include "common.h"

typedef struct { s32 a, b, c, d; } V;
#ifndef TARGET_PC /* on PC, port_decls.h declares the loader's functions */
extern void func_80003BD0(V *, u16);
extern void *func_800007D4(s32);
extern void func_8000062C(s32, void *, s32);
extern void func_80003D64(void *, s32);
extern void func_8000093C(void *);
#endif

/* Loads the resource arg1 into RAM at arg2 and returns its descriptor (func_80003BD0). A compressed resource is read
 * whole into a heap block, unpacked into arg2 (func_80003D64) and the block freed; when the heap has no room for it,
 * nothing is loaded and the descriptor returned is all zeros. Any other resource is read straight to arg2. */
#ifdef TARGET_PC
/* PC: the same reads and the same heap traffic, with the descriptor as the 16-byte ResDesc of port.h and the
 * destination as a pointer (an s32 on N64). Once a resource is loaded, it tells the port through port_res_loaded, the
 * one place where every resource this function loads reaches RAM whole. The packed data is a heap block, so it is
 * aligned for the int * that func_80003D64 takes. */
ResDesc func_80003C94(u16 id, void *dst) {
    ResDesc v;
    u8 *p;

    func_80003BD0(&v, id);
    if (v.packed > 0) {
        p = func_800007D4(v.packed);
        if (p == NULL) {
            v.start = 0;
            v.end = 0;
            v.size = 0;
            v.packed = 0;
            return v;
        }
        func_8000062C(v.start, p, v.packed);
        func_80003D64((int *)p, dst);
        func_8000093C(p);
    } else {
        func_8000062C(v.start, dst, v.size);
    }
    port_res_loaded(id, dst, v.size);
    return v;
}
#else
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
#endif
