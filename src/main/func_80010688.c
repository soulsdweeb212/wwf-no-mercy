#include "common.h"

#ifndef TARGET_PC /* on PC, the records are port.h's SceneNode, ModelPart and WorkBlock */
typedef struct E34_80010688 { u8 p0[2]; s8 a; s8 b; u8 p1[2]; u8 c; u8 p2[0xD]; s32 d; u8 pad[0x1C]; } E34;
typedef struct { u8 p0[0xC]; s32 c; s32 s10; s32 *q; u8 p1[2]; u8 e; } O;
typedef struct { s32 f0; u8 p[0x28]; s16 g; s16 h; s32 j; s32 i; } Q;
typedef struct O2_80010688 { u8 p0[0xC]; s32 c; s32 s10; Q *q; u8 p1[2]; u8 e; } O2;
#endif
int func_80001684(void *, s8);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000CAA8 */
void func_8000CAA8(void *);
#endif
void func_80010034(void *);
void func_8000093C(void *);

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8001062C */
void func_8001062C(O *o, E34 *e, s32 a2, s16 i);
#endif

/* func_80010688 - name: attachModelPart(object, parts, list, index)
 *
 * Makes an object draw one model part with the given display list. parts[index] (0x34 bytes each) gives the vertices
 * and how many there are; list is what the renderer calls for it.
 *   - object +0x1A = the part's +0x06 (its combiner choice); object +0x0C = the part's vertices (+0x14).
 *   - setFirstWorkBlock (func_80001684) gives the object its work block, here with the part's vertex count (+0x02).
 *   - The work block: +0x00 = 1; +0x2C = the vertex count and +0x2E = the part's first vertex (+0x03); +0x30 = the
 *     vertices; +0x34 = list.
 *
 * Terms:
 *   model part  a 0x34-byte record of one small mesh (func_8000C398.c).
 *   work block  the 0xB8-byte record that the renderer draws as one mesh: key +0x00, owner +0x04, vertex count and
 *               first vertex +0x2C, vertices +0x30, display list +0x34 (func_800016E4.c).
 *
 * Callers: func_80023E9C (setUpEffects), func_80024F84 and func_8002585C. attachVertexList (func_80023598) does the
 * same for vertices that are not in a model part.
 */
#ifdef TARGET_PC
/* PC: a2 is the address of a display list. port_decls.h declares the records void *, because each file reads them
 * through views of its own. */
void func_80010688(void *node, void *parts, void *a2, s16 i) {
    SceneNode *o = node;
    ModelPart *t = (ModelPart *)parts + i;
    WorkBlock *q;

    o->unk1A = t->unk6;
    o->vtx = t->vtx;
    func_80001684(o, t->vtxCount);
    q = o->work;
    q->key = 1;
    q->vtxCount = t->vtxCount;
    q->firstVtx = t->firstVtx;
    q->vtx = t->vtx;
    q->dl = a2;
}
#else
void func_80010688(O2 *o, E34 *e, s32 a2, s16 i) {
    E34 *t = (E34 *)(i * 0x34 + (s32)e);
    Q *q;
    o->e = t->c;
    o->c = t->d;
    func_80001684(o, t->a);
    q = o->q;
    q->f0 = 1;
    q->g = (s8)(u8)t->a;
    q->h = (s8)t->b;
    q->j = t->d;
    q->i = a2;
}
#endif


