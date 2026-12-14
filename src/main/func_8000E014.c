#include "common.h"

typedef struct S88 {
    s32 a;
    u16 n;
    u16 i;
    s32 b;
    u16 m;
    u16 j;
} S88;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800007D4 */
s32 func_800007D4(s32);
#endif
void func_80001684(void *, s32);
void func_8000161C(void *);

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80010980 */
s32 func_80010980(S88 *p, s32 cnt);
#endif

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80010800 */
void func_80010800(u16 *p, u8 mode);
#endif

#ifdef TARGET_PC
/* PC: z is the vertices' address (port_decls.h, MeshPart). */
typedef struct A2 {
    u8 pad[2];
    s8 x;
    s8 y;
    void *z;
} A2;
_Static_assert(offsetof(A2, z) == offsetof(MeshPart, vtx), "A2's layout");
#else
typedef struct A2 {
    u8 pad[2];
    s8 x;
    s8 y;
    s32 z;
} A2;
#endif
#ifdef TARGET_PC
/* PC: these two are port.h's records, whose addresses take 8 bytes each. */
typedef WorkBlock B0;
typedef SceneNode A0;
#else
typedef struct B0 {
    u8 pad[0x2C];
    s16 x;
    s16 y;
    s32 z;
    s32 w;
} B0;
typedef struct A0 {
    u8 pad[0xC];
    s32 c;
    s32 pad2;
    B0 *d;
} A0;
#endif
#ifdef TARGET_PC
/* PC: the record is a model part (port.h's ModelPart); q is its list's address. */
typedef struct A1 {
    u8 pad[offsetof(ModelPart, dl)];
    Gfx *q;
} A1;
#else
typedef struct A1 {
    u8 pad[0x18];
    s32 q;
} A1;
#endif

void func_8000E014(A0 *a, A1 *b, A2 *c) {
    B0 *d;
#ifdef TARGET_PC
    a->vtx = c->z;
    func_80001684(a, c->x);
    d = a->work;
    d->vtx = c->z;
    d->vtxCount = c->x;
    d->firstVtx = c->y;
    d->dl = b->q;
#else
    a->c = c->z;
    func_80001684(a, c->x);
    d = a->d;
    d->z = c->z;
    d->x = c->x;
    d->y = c->y;
    d->w = b->q;
#endif
    func_8000161C(a);
}
