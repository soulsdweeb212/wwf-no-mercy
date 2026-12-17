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

/* func_8001089C - name: makeModelPool(pool, vertexCount, commandCount)
 *
 * Gives a model pool fresh memory: frees its old blocks, if it has any, then takes a heap block for vertexCount
 * vertices (16 bytes each; the block at +0x00, the count at +0x04) and one for commandCount display-list commands (8
 * bytes each; +0x08, +0x0C), with nothing handed out yet (+0x06 and +0x0E = 0).
 *
 * Terms:
 *   model pool  a 16-byte record from which pooled meshes take their vertices and lists piece by piece
 *               (poolTakeVertices, func_80010980; poolTakeCommands, func_800109E8), so that small meshes share two
 *               blocks.
 *   heap block  memory from the game's heap (func_800007D4), given back with func_8000093C.
 *
 * Callers: func_80023E9C (setUpEffects: the four pools D_80088708 of 36 vertices and 22 commands), func_800140B4 and
 * func_8001692C.
 */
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

