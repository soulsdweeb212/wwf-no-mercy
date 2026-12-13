#include "common.h"

typedef struct A_8000C58C { s32 a, b, c; void *d; s32 e; struct T *f; u8 pad[2]; s8 g; } A;
struct T { s32 x; u8 pad[0x2C-4]; s16 h, i; s32 j, k; };
#ifdef TARGET_PC
/* PC: B is a model part (port.h's ModelPart), whose vertices (p14), lists (p18, p1c) and pool (p30) are addresses. */
typedef struct B_8000C58C {
    s8 p0, p1, p2, p3; u8 pad[2]; u8 p6; u8 pad2[offsetof(ModelPart, vtx) - 7];
    void *p14; Gfx *p18; Gfx *p1c; u8 pad4[offsetof(ModelPart, pool) - offsetof(ModelPart, tex)]; void *p30;
} B;
_Static_assert(sizeof(B) == sizeof(ModelPart) && offsetof(B, p30) == offsetof(ModelPart, pool), "B's layout");
#else
typedef struct B_8000C58C { s8 p0, p1, p2, p3; u8 pad[2]; u8 p6; u8 pad2; u8 pad3[0xC]; struct T *p14; s32 p18; s32 p1c; u8 pad4[0x10]; s32 p30; } B;
#endif
extern void func_8000161C(A *);
extern void func_80001684(A *, s8);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000C398 */
extern void func_8000C398(B *, s16);
#endif
/* Gives the model part b (func_8000C398.c) its mesh arg3, its vertices and lists taken from the pool arg2 (0: the
 * heap; +0x30), and fills the scene node a and its record a->f from the part (its +0x06 flag, its vertices, vertex
 * count and first vertex, and its material list, or the triangle list when there is none); then stores arg4 to arg6
 * in a. */
#ifdef TARGET_PC
/* PC: port_decls.h declares the record parameters void *, because each file reads the records through views of its
 * own. arg2 and arg4 to arg6 are addresses, s32 on the N64. */
void func_8000C58C(void *node, void *part, void *arg2, s16 arg3, void *arg4, void *arg5, void *arg6) {
    A *a = node;
    B *b = part;
    struct T *t;
    Gfx *v, *w;
#else
void func_8000C58C(A *a, B *b, s32 arg2, s16 arg3, s32 arg4, s32 arg5, s32 arg6) {
    struct T *t;
    s32 v, w;
#endif
    b->p30 = arg2;
    func_8000C398(b, arg3);
    a->g = b->p6;
    a->d = b->p14;
    func_80001684(a, b->p2);
    t = a->f;
    t->x = 1;
#ifdef TARGET_PC
    t->j = b->p14;
#else
    t->j = (s32)b->p14;
#endif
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
