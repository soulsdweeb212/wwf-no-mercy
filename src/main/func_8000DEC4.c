#include "common.h"

#ifdef TARGET_PC
/* PC: p8 and p14 are addresses; the record is port_decls.h's MeshRing. A command is port.h's Gfx. */
typedef Gfx G;
typedef struct { u16 u0; u16 idx; void *p4; void *p8[3]; void *p14; G *dl[3]; } A0;
_Static_assert(sizeof(A0) == sizeof(MeshRing), "A0's layout");
#else
typedef struct { u32 w0, w1; } G;
typedef struct { u16 u0; u16 idx; void *p4; int p8[3]; int p14; G *dl[3]; } A0;
#endif
#ifdef TARGET_PC
/* PC: these two are port.h's records, whose addresses take 8 bytes each. */
typedef WorkBlock Q;
typedef SceneNode A1;
#else
typedef struct { char pad[0x2C]; s16 s2C, s2E; int i30, i34; } Q;
typedef struct { char pad[0xC]; int pC; int p10; Q *p14; } A1;
#endif
#ifdef TARGET_PC
/* PC: p8 is the address of a list; the records are port_decls.h's MeshPart and TexPart. */
typedef struct { u8 b0; s8 b1; s8 b2; s8 b3; void *p4; G *p8; } A2;
typedef struct { char pad[8]; G *p8; } A3;
#else
typedef struct { u8 b0; s8 b1; s8 b2; s8 b3; void *p4; u32 p8; } A2;
typedef struct { char pad[8]; u32 p8; } A3;
#endif
#ifndef TARGET_PC /* on PC, bcopy is declared below, with the types of its definition */
void bcopy(void *, int, int);
#endif
#ifdef TARGET_PC
void *bcopy(const void *, void *, s32);
#endif
void func_80001684(A1 *, int);
void func_8000161C(A1 *);
void func_8000DEC4(A0 *a, A1 *b, A2 *c, A3 *d) {
#ifdef TARGET_PC
    /* PC: t is the address of the vertices. */
    void *t;
#else
    int t;
#endif
    G *g, *h, *i;
    Q *q;
    a->idx = ((s16)(a->idx + 1)) % 3;
    t = a->p8[(s16)a->idx];
    bcopy(c->p4, t, c->b2 << 4);
    g = a->dl[(s16)a->idx];
    h = g++;
    h->w0 = 0xDE000000;
#ifdef TARGET_PC
    h->w1 = DL_ADDR(d->p8);
#else
    h->w1 = d->p8 - 0x80000000;
#endif
    i = g++;
    i->w0 = 0xDE000000;
#ifdef TARGET_PC
    i->w1 = DL_ADDR(c->p8);
#else
    i->w1 = c->p8 - 0x80000000;
#endif
    g->w0 = 0xDF000000;
    g->w1 = 0;
#ifdef TARGET_PC
    b->vtx = t;
    func_80001684(b, c->b2);
    q = b->work;
    q->vtx = t;
    q->vtxCount = c->b2;
    q->firstVtx = c->b3;
    q->dl = a->dl[(s16)a->idx];
#else
    b->pC = t;
    func_80001684(b, c->b2);
    q = b->p14;
    q->i30 = t;
    q->s2C = c->b2;
    q->s2E = c->b3;
    q->i34 = (int)a->dl[(s16)a->idx];
#endif
    func_8000161C(b);
}
