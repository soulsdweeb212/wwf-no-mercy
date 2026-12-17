#include "common.h"

typedef struct {
    u8 pad0[0x28];
    f32 unk28;
} Light;

typedef struct {
    u8 pad0[0x10];
    u8 *unk10;
    Light *unk14;
    u8 unk18;
    u8 pad19[0xD3];
} Node;

typedef struct {
    u8 *unk0;
    s32 unk4;
    Node unk8;
} Spr;

typedef struct {
    u8 pad0[0x14];
    Light *unk14;
    u8 unk18;
    u8 pad19[0x15F];
} Slot;

extern u8 D_800F3DA0[];
extern Slot D_8014B730[32];
extern s32 D_8014E634;
extern Spr D_80150640[32];
extern s16 D_801525B4;

/* func_8011E404_ovl2 - name: sortSceneObjects(depth)
 *
 * Hides the scene models when they are off, or shows those that have a model; then sets each shown quad's node flags
 * to 5 or 0 by its depth against depth (inferred: in front of or behind the wrestlers).
 *
 * Worth knowing:
 *   - depth is the result of func_800DA3F4_ovl1, which func_800DA568_ovl1 leaves in a0 for func_800DEC8C_ovl1, which
 *     passes it on unchanged (defined without parameters).
 */
void func_8011E404_ovl2(s32 arg0) {
    Node *n;
    Slot *p;
    Light *l;
    s32 i;

    if (D_8014E634 < 0) {
        for (i = 0; i < 32; i++) {
            n = &D_80150640[i].unk8;
            n->unk10 = D_800F3DA0;
            n->unk18 |= 0x80;
        }
    } else {
        for (i = 0; i < D_801525B4; i++) {
            n = &D_80150640[i].unk8;
            if (*D_80150640[i].unk0 == 0) {
                n->unk18 = 0x80;
            } else {
                n->unk18 = 6;
            }
        }
    }
    for (i = 0; i < 32; i++) {
        p = &D_8014B730[i];
        l = p->unk14;
        if (!(p->unk18 & 0x80)) {
            if ((s32)l->unk28 < arg0) {
                p->unk18 = 5;
            } else {
                p->unk18 = 0;
            }
        }
    }
}
