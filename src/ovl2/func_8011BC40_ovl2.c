#include "common.h"

#ifdef TARGET_PC
/* PC: the records of D_8014B730 are port_decls.h's SceneQuad, whose node takes more room on the PC: unk18 is its node's
 * flags and unk5C its matrix world. */
typedef SceneQuad Slot;
#else
typedef struct {
    u8 pad0[0x18];
    u8 unk18;
    u8 pad19[0x43];
    f32 unk5C[4][4];
    u8 pad9C[0xC4];
    s16 unk160;
    s16 unk162;
    s16 unk164;
    s16 unk166;
    u8 pad168[0xC];
    f32 unk174;
} Slot;
#endif

#ifdef TARGET_PC
/* PC: func_80002268's definition takes the first node of a list (port.h's SceneNode). */
void func_80002268(SceneNode *first);
#else
void func_80002268(Slot *);
#endif
void func_80035D50(f32 (*)[4], f32, f32, f32, f32, f32, f32, f32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80038B20 */
void func_80038B20(f32 (*)[4], f32, f32, f32, f32 *, f32 *, f32 *);
#endif
void func_800E2070_ovl1(f32 *, f32 *, f32 *, f32 *, f32 *, f32 *);
void func_8011D734_ovl2(f32, f32, f32);
#ifndef TARGET_PC /* on PC, port_decls.h declares D_8014B730 */
extern Slot D_8014B730[32];
#endif

/* func_8011BC40_ovl2 - name: placeSceneQuads()
 *
 * Updates the matrices of the quads' nodes (func_80002268), then turns each quad in use to face the camera
 * (func_800E2070_ovl1 gives its angles) at its scale, and hides the others; then the models (func_8011D734_ovl2).
 */
void func_8011BC40_ovl2(void) {
    f32 m[4][4];
    f32 a;
    f32 b;
    f32 c;
    f32 d;
    f32 e;
    f32 f;
    Slot *p;
    s32 i;

#ifdef TARGET_PC
    /* PC: the list starts at the first quad's node. */
    func_80002268(&D_8014B730[0].node);
#else
    func_80002268(D_8014B730);
#endif
    func_800E2070_ovl1(&a, &b, &c, &d, &e, &f);
    for (i = 0, p = D_8014B730; i < 32; i++, p++) {
        if (p->unk160 > 0) {
#ifdef TARGET_PC
            /* PC: the node's flags and matrix by their SceneNode names. */
            p->node.unk18 &= 0x7F;
            func_80038B20(p->node.world, 0.0f, 0.0f, 0.0f, &a, &b, &c);
            func_80035D50(p->node.world, d, e, f, p->unk174 * 0.5f * (1.0 / 256) * p->unk164, a, b, c);
#else
            p->unk18 &= 0x7F;
            func_80038B20(p->unk5C, 0.0f, 0.0f, 0.0f, &a, &b, &c);
            func_80035D50(p->unk5C, d, e, f, p->unk174 * 0.5f * (1.0 / 256) * p->unk164, a, b, c);
#endif
        } else {
#ifdef TARGET_PC
            /* PC: the node's flags by their name, as above. */
            p->node.unk18 |= 0x80;
#else
            p->unk18 |= 0x80;
#endif
        }
    }
    func_8011D734_ovl2(d, e, f);
}
