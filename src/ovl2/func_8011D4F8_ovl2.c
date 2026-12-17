#include "common.h"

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

void func_800015B4(Node *, s32, f32, f32, f32);
void func_8000161C(Node *);
void func_80001684(Node *, s32);
void func_80035D50(f32 (*)[4], f32, f32, f32, f32, f32, f32, f32);
void bcopy(void *, void *, s32);
extern u8 D_800F3DA0[];
extern Node D_801055C0;
extern u8 D_80131230[];
extern Unk80150640 D_80150640[32];

/* func_8011D4F8_ovl2 - name: initSceneModels()
 *
 * Sets up the node D_801055C0 and the 32 scene models of D_80150640 as its hidden children, each with an empty display
 * list and no siblings yet.
 */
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
