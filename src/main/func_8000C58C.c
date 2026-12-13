#include "common.h"

typedef struct A_8000C58C { s32 a, b, c; void *d; s32 e; struct T *f; u8 pad[2]; s8 g; } A;
struct T { s32 x; u8 pad[0x2C-4]; s16 h, i; s32 j, k; };
typedef struct B_8000C58C { s8 p0, p1, p2, p3; u8 pad[2]; u8 p6; u8 pad2; u8 pad3[0xC]; struct T *p14; s32 p18; s32 p1c; u8 pad4[0x10]; s32 p30; } B;
extern void func_8000161C(A *);
extern void func_80001684(A *, s8);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000C398 */
extern void func_8000C398(B *, s16);
#endif
/* Gives the model part b (func_8000C398.c) its mesh arg3, its vertices and lists taken from the pool arg2 (0: the
 * heap; +0x30), and fills the scene node a and its record a->f from the part (its +0x06 flag, its vertices, vertex
 * count and first vertex, and its material list, or the triangle list when there is none); then stores arg4 to arg6
 * in a. */
void func_8000C58C(A *a, B *b, s32 arg2, s16 arg3, s32 arg4, s32 arg5, s32 arg6) {
    struct T *t;
    s32 v, w;
    b->p30 = arg2;
    func_8000C398(b, arg3);
    a->g = b->p6;
    a->d = b->p14;
    func_80001684(a, b->p2);
    t = a->f;
    t->x = 1;
    t->j = (s32)b->p14;
    t->h = (s8)(u8)b->p2;
    t->i = (s8)(u8)b->p3;
    v = b->p18;
    if (v) {
        t->k = v;
    } else {
        w = b->p1c;
        if (w) t->k = w;
    }
    func_8000161C(a);
    a->a = arg4;
    a->b = arg5;
    a->c = arg6;
}
