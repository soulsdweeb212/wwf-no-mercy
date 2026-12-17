#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 5 uses 0x80150640 for a variable of its own; overlay 2's is D_80150640_ovl2. */
#define D_80150640 D_80150640_ovl2
#endif

typedef struct Node {
    struct Node *unk0;
    struct Node *unk4;
    struct Node *unk8;
    u8 *unkC;
    u8 *unk10;
    s32 unk14;
    u8 unk18;
    u8 pad19[3];
    f32 unk1C[4][4];
    u8 pad5C[0x90];
} Node;

typedef struct {
    s32 unk0;
    s32 unk4;
    Node unk8;
} Unk80150640;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800015B4 */
void func_800015B4(Node *, s32, f32, f32, f32);
#endif
#ifdef TARGET_PC
/* PC: the types of func_8000161C's and func_80001684's definitions, which take any scene node. */
void func_8000161C(void *arg0);
void func_80001684(void *object, s8 mode);
#else
void func_8000161C(Node *);
void func_80001684(Node *, s32);
#endif
void func_80035D50(f32 (*)[4], f32, f32, f32, f32, f32, f32, f32);
void bcopy(void *, void *, s32);
#ifdef TARGET_PC
/* PC: the nodes are port.h's SceneNode, inside port_decls.h's SceneModel for the records of D_80150640. port_decls.h
 * declares overlay 1's node D_801055C0 and list D_800F3DA0. */
extern u8 D_80131230[];
#else
extern u8 D_800F3DA0[];
extern Node D_801055C0;
extern u8 D_80131230[];
extern Unk80150640 D_80150640[32];
#endif

/* func_8011D4F8_ovl2 - name: initSceneModels()
 *
 * Sets up the node D_801055C0 and the 32 scene models of D_80150640 as its hidden children, each with an empty display
 * list and no siblings yet.
 */
#ifdef TARGET_PC
/* PC: the same steps on port.h's SceneNode and port_decls.h's SceneModel, whose fields the N64 version reaches by
 * their N64 offsets (unk4 is the first child, unk8 the next sibling, unkC the vertices, unk10 the display list). */
void func_8011D4F8_ovl2(void) {
    f32 m[4][4];
    SceneModel *p;
    SceneNode *q;
    s32 i;

    p = D_80150640;
    func_800015B4(&D_801055C0, 6, 0.0f, 0.0f, 0.0f);
    D_801055C0.child = &p->node;
    func_80035D50(m, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f);
    for (i = 0, p = D_80150640; i < 32; i++, p++) {
        q = &p->node;
        func_800015B4(q, 6, 0.0f, 0.0f, 0.0f);
        q->vtx = D_80131230;
        q->dl = D_800F3DA0;
        func_80001684(q, 1);
        func_8000161C(q);
        q->parent = &D_801055C0;
        q->next = NULL;
        q->child = NULL;
        q->unk18 |= 0x80;
        bcopy(m, q->local, 0x40);
    }
}
#else
void func_8011D4F8_ovl2(void) {
    f32 m[4][4];
    Unk80150640 *p;
    Node *q;
    s32 i;

    p = D_80150640;
    func_800015B4(&D_801055C0, 6, 0.0f, 0.0f, 0.0f);
    D_801055C0.unk4 = &p->unk8;
    func_80035D50(m, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f);
    for (i = 0, p = D_80150640; i < 32; i++, p++) {
        q = &p->unk8;
        func_800015B4(q, 6, 0.0f, 0.0f, 0.0f);
        q->unkC = D_80131230;
        q->unk10 = D_800F3DA0;
        func_80001684(q, 1);
        func_8000161C(q);
        q->unk0 = &D_801055C0;
        q->unk8 = NULL;
        q->unk4 = NULL;
        q->unk18 |= 0x80;
        bcopy(m, q->unk1C, 0x40);
    }
}
#endif
