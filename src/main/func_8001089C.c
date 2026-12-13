#include "common.h"

typedef struct S88 {
    s32 a;
    u16 n;
    u16 i;
    s32 b;
    u16 m;
    u16 j;
} S88;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800007D4 and func_8000093C */
s32 func_800007D4(s32);
void func_8000093C(s32);
#endif
void func_80001684(s32);
void func_8000161C(void *);

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80010980 */
s32 func_80010980(S88 *p, s32 cnt);
#endif

#ifdef TARGET_PC
/* PC: the record is port.h's ModelPool, whose two blocks are addresses. A command has 8 bytes on the N64, 16 here. */
void func_8001089C(void *pool, u16 a, u16 b) {
    ModelPool *p = pool;

    if (p->vtx != NULL) {
        func_8000093C(p->vtx);
        p->vtx = NULL;
    }
    p->vtxUsed = 0;
    p->vtxCap = a;
    p->vtx = func_800007D4(a * 16);
    if (p->cmd != NULL) {
        func_8000093C(p->cmd);
        p->cmd = NULL;
    }
    p->cmdUsed = 0;
    p->cmdCap = b;
    p->cmd = func_800007D4(b * sizeof(Gfx));
}
#else
void func_8001089C(S88 *p, u16 a, u16 b) {
    if (p->a != 0) {
        func_8000093C(p->a);
        p->a = 0;
    }
    p->i = 0;
    p->n = a;
    p->a = func_800007D4(a * 16);
    if (p->b != 0) {
        func_8000093C(p->b);
        p->b = 0;
    }
    p->j = 0;
    p->m = b;
    p->b = func_800007D4(b * 8);
}
#endif


typedef struct A2 {
    u8 pad[2];
    s8 x;
    s8 y;
    s32 z;
} A2;
typedef struct A0 {
    u8 pad[0xC];
    s32 c;
    struct B0 *d;
} A0;
typedef struct B0 {
    u8 pad[0x2C];
    s16 x;
    s16 y;
    s32 z;
    s32 w;
} B0;
typedef struct A1 {
    u8 pad[0x18];
    s32 q;
} A1;

