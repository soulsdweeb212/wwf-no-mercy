#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800015B4, D_800F36C8 and the nodes (port.h's SceneNode) */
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
extern u8 D_800F3688[];
extern u8 D_800F36C8[];
extern Node D_80105A38;
extern Node D_80105820;
extern Node D_80106530;
#else
/* PC: the types of the definitions of func_8000161C and func_80001684; the vertices as on the N64. */
void func_8000161C(void *arg0);
void func_80001684(void *object, s8 mode);
extern u8 D_800F3688[];
#endif

/* func_8011388C_ovl3 - name: setUpBackNodes(parent, next)
 *
 * Sets up three scene nodes in overlay 1's memory, D_80105A38, D_80105820 and D_80106530, chained in that order and
 * then to next, all under parent: each gets its kind (0, 3, 5) from func_800015B4, overlay 1's four vertices
 * (0x800F3688) and display list D_800F36C8, a work block (func_80001684, func_8000161C), and 16384 (-16384 for the
 * last) at +0x24 of its work block. Returns the first node.
 *
 * Worth knowing:
 *   - func_80108574_ovl3 hangs them under overlay 1's root node D_80105900 and before overlay 3's menu nodes
 *     D_801583B8. The last node's display list is replaced each frame by func_80117A84_ovl3's (D_80106540), so the
 *     three are the menus' layers (inferred).
 */
#ifdef TARGET_PC
/* PC: parent, the node the three nodes hang under, is an address that the N64 keeps in an s32 (arg0); the nodes are
 * port.h's SceneNode, whose fields lie elsewhere on the PC. The types of func_8000161C and func_80001684 are their
 * definitions'. */
SceneNode *func_8011388C_ovl3(SceneNode *parent, SceneNode *next) {
    func_800015B4(&D_80105A38, 0, 0.0f, 0.0f, 0.0f);
    D_80105A38.next = &D_80105820;
    D_80105A38.parent = parent;
    D_80105A38.vtx = D_800F3688;
    D_80105A38.dl = D_800F36C8;
    func_80001684(&D_80105A38, 1);
    func_8000161C(&D_80105A38);
    D_80105A38.work->unk24 = 16384.0f;
    func_800015B4(&D_80105820, 3, 0.0f, 0.0f, 0.0f);
    D_80105820.next = &D_80106530;
    D_80105820.parent = parent;
    D_80105820.vtx = D_800F3688;
    D_80105820.dl = D_800F36C8;
    func_80001684(&D_80105820, 1);
    func_8000161C(&D_80105820);
    D_80105820.work->unk24 = 16384.0f;
    func_800015B4(&D_80106530, 5, 0.0f, 0.0f, 0.0f);
    D_80106530.next = next;
    D_80106530.parent = parent;
    D_80106530.vtx = D_800F3688;
    D_80106530.dl = D_800F36C8;
    func_80001684(&D_80106530, 1);
    func_8000161C(&D_80106530);
    D_80106530.work->unk24 = -16384.0f;
    return &D_80105A38;
}
#else
Node *func_8011388C_ovl3(s32 arg0, Node *arg1) {
    func_800015B4(&D_80105A38, 0, 0.0f, 0.0f, 0.0f);
    D_80105A38.unk8 = &D_80105820;
    D_80105A38.unk0 = arg0;
    D_80105A38.unkC = D_800F3688;
    D_80105A38.unk10 = D_800F36C8;
    func_80001684(&D_80105A38, 1);
    func_8000161C(&D_80105A38);
    D_80105A38.unk14->unk24 = 16384.0f;
    func_800015B4(&D_80105820, 3, 0.0f, 0.0f, 0.0f);
    D_80105820.unk8 = &D_80106530;
    D_80105820.unk0 = arg0;
    D_80105820.unkC = D_800F3688;
    D_80105820.unk10 = D_800F36C8;
    func_80001684(&D_80105820, 1);
    func_8000161C(&D_80105820);
    D_80105820.unk14->unk24 = 16384.0f;
    func_800015B4(&D_80106530, 5, 0.0f, 0.0f, 0.0f);
    D_80106530.unk8 = arg1;
    D_80106530.unk0 = arg0;
    D_80106530.unkC = D_800F3688;
    D_80106530.unk10 = D_800F36C8;
    func_80001684(&D_80106530, 1);
    func_8000161C(&D_80106530);
    D_80106530.unk14->unk24 = -16384.0f;
    return &D_80105A38;
}
#endif
