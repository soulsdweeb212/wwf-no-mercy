#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 5 uses 0x80150640 for a variable of its own; overlay 2's is D_80150640_ovl2. */
#define D_80150640 D_80150640_ovl2
#endif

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

#ifdef TARGET_PC
/* PC: the records of D_80150640 are port_decls.h's SceneModel and those of D_8014B730 its SceneQuad, whose nodes
 * (port.h's SceneNode) take more room on the PC. */
typedef SceneModel Spr;
#else
typedef struct {
    u8 *unk0;
    s32 unk4;
    Node unk8;
} Spr;
#endif

#ifdef TARGET_PC
/* PC: as above. */
typedef SceneQuad Slot;
#else
typedef struct {
    u8 pad0[0x14];
    Light *unk14;
    u8 unk18;
    u8 pad19[0x15F];
} Slot;
#endif

#ifdef TARGET_PC
/* PC: port_decls.h declares D_8014B730, D_80150640_ovl2 and overlay 1's list D_800F3DA0. */
extern s32 D_8014E634;
#else
extern u8 D_800F3DA0[];
extern Slot D_8014B730[32];
extern s32 D_8014E634;
extern Spr D_80150640[32];
#endif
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
#ifdef TARGET_PC
/* PC: the same steps through the nodes' SceneNode names (unk10 is the display list, unk14 the work block, unk18 the
 * flags) and the model's first byte by its SceneModelInfo name. */
void func_8011E404_ovl2(s32 arg0) {
    SceneNode *n;
    SceneQuad *p;
    WorkBlock *l;
    s32 i;

    if (D_8014E634 < 0) {
        for (i = 0; i < 32; i++) {
            n = &D_80150640[i].node;
            n->dl = D_800F3DA0;
            n->unk18 |= 0x80;
        }
    } else {
        for (i = 0; i < D_801525B4; i++) {
            n = &D_80150640[i].node;
            if (D_80150640[i].unk0->unk0 == 0) {
                n->unk18 = 0x80;
            } else {
                n->unk18 = 6;
            }
        }
    }
    for (i = 0; i < 32; i++) {
        p = &D_8014B730[i];
        l = p->node.work;
        if (!(p->node.unk18 & 0x80)) {
            if ((s32)l->unk28 < arg0) {
                p->node.unk18 = 5;
            } else {
                p->node.unk18 = 0;
            }
        }
    }
}
#else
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
#endif
