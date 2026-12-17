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
    s32 unk18;
    f32 unk1C[4][4];
    u8 pad5C[0x88];
    s16 unkE4;
    s16 unkE6;
    s8 unkE8;
    s8 unkE9;
    s16 unkEA;
    s16 unkEC;
    s16 unkEE;
} Node;

void func_800015B4(Node *, s32, f32, f32, f32);
void func_8000161C(Node *);
void func_80001684(Node *, s32);
void func_80035D50(f32 (*)[4], f32, f32, f32, f32, f32, f32, f32);
void func_801177C8_ovl2(void);
void bcopy(void *, void *, s32);
extern u8 D_80131208[];
extern u8 D_80131218[];
extern Node D_8015C908[4];
extern s32 D_8015CCF8;
extern s32 D_8015CD3C;

/* func_8011A714_ovl2 - name: initScenePictures(parent)
 *
 * Sets up the four scene pictures of D_8015C908 as children of parent: each a scene node with one vertex and an empty
 * display list, siblings in a row, scale 0x100, its work block's +0x24 = 8192 (inferred: far at the back). Clears the
 * scene's kind and returns the first one's node.
 *
 * Worth knowing:
 *   - The C takes parent as an s32 and returns D_8015C908, whose first record starts with its node. func_80106FF0_ovl2
 *     passes its own parent.
 */
Node *func_8011A714_ovl2(s32 arg0) {
    f32 m[4][4];
    Node *p;
    s32 i;

    func_80035D50(m, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f);
    for (i = 0; i < 4; i++) {
        D_8015C908[i].unkE8 = 0;
        D_8015C908[i].unkE6 = 0;
        D_8015C908[i].unkEC = 0;
        D_8015C908[i].unkE4 = 0x100;
        p = &D_8015C908[i];
        func_800015B4(p, 0, 0.0f, 0.0f, 0.0f);
        p->unkC = D_80131208;
        p->unk10 = D_80131218;
        func_80001684(p, 1);
        func_8000161C(p);
        p->unk0 = arg0;
        if (i < 3) {
            p->unk8 = &D_8015C908[i + 1];
        } else {
            p->unk8 = NULL;
        }
        bcopy(m, p->unk1C, 0x40);
        p->unk14->unk24 = 8192.0f;
    }
    D_8015CCF8 = D_8015CD3C = 0;
    func_801177C8_ovl2();
    return D_8015C908;
}
