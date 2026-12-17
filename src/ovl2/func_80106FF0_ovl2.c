#include "common.h"

typedef struct {
    u8 pad0[0x24];
    f32 unk24;
} Light;

typedef struct Node {
    s32 unk0;
    s32 unk4;
    struct Node *unk8;
    u8 *unkC;
    u8 *unk10;
    Light *unk14;
    u8 pad18[0xC8];
} Node;

void func_800015B4(Node *, s32, f32, f32, f32);
void func_8000161C(Node *);
void func_80001684(Node *, s32);
Node *func_8011A714_ovl2(s32);
extern u8 D_800F3688[];
extern u8 D_800F36C8[];
extern Node D_801338E0;
extern Node D_801339C0;
extern Node D_80133AA0;

/* func_80106FF0_ovl2 - name: buildOpeningNodes(parent)
 *
 * Sets up overlay 2's three scene nodes D_801338E0, D_801339C0 and D_80133AA0 as siblings under parent, and returns
 * the first. Each gets its type (0, 3 and 5), the vertices D_800F3688 and the display list D_800F36C8, a work block
 * (func_80001684) and a place on the list of things to draw (func_8000161C). The third node's next sibling is the
 * first of the four nodes that func_8011A714_ovl2 builds.
 *
 * Terms:
 *   work block   what the renderer draws for a node (func_80001684 gives a node its work block).
 *
 * Worth knowing:
 *   - It sets +0x24 of each work block to 32767.0, -32767.0 for the third (inferred: a depth that puts the first two
 *     in front of everything and the third behind).
 *   - func_801075DC_ovl2 and func_80107964_ovl2 write the nodes' display lists (their +0x10) each frame.
 */
Node *func_80106FF0_ovl2(s32 arg0) {
    func_800015B4(&D_801338E0, 0, 0.0f, 0.0f, 0.0f);
    D_801338E0.unk8 = &D_801339C0;
    D_801338E0.unk0 = arg0;
    D_801338E0.unkC = D_800F3688;
    D_801338E0.unk10 = D_800F36C8;
    func_80001684(&D_801338E0, 1);
    func_8000161C(&D_801338E0);
    D_801338E0.unk14->unk24 = 32767.0f;
    func_800015B4(&D_801339C0, 3, 0.0f, 0.0f, 0.0f);
    D_801339C0.unk8 = &D_80133AA0;
    D_801339C0.unk0 = arg0;
    D_801339C0.unkC = D_800F3688;
    D_801339C0.unk10 = D_800F36C8;
    func_80001684(&D_801339C0, 1);
    func_8000161C(&D_801339C0);
    D_801339C0.unk14->unk24 = 32767.0f;
    func_800015B4(&D_80133AA0, 5, 0.0f, 0.0f, 0.0f);
    D_80133AA0.unk8 = func_8011A714_ovl2(arg0);
    D_80133AA0.unk0 = arg0;
    D_80133AA0.unkC = D_800F3688;
    D_80133AA0.unk10 = D_800F36C8;
    func_80001684(&D_80133AA0, 1);
    func_8000161C(&D_80133AA0);
    D_80133AA0.unk14->unk24 = -32767.0f;
    return &D_801338E0;
}
