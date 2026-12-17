#include "common.h"

#ifdef TARGET_PC
/* PC: D_80105900 is overlay 1's root scene node (port_decls.h, port.h's SceneNode); overlay 2 hangs its own nodes
 * under it. */
SceneNode *func_80106FF0_ovl2(SceneNode *parent);

void func_801067B4_ovl2(void) {
    SceneNode *firstNode;

    func_800015B4(&D_80105900, 0, 0.0f, 0.0f, 0.0f);
    firstNode = func_80106FF0_ovl2(&D_80105900);
    D_80105900.child = firstNode;
}
#else
typedef struct {
    s32 unk0;
    s32 unk4;
} Unk80105900;

void func_800015B4(Unk80105900 *, s32, f32, f32, f32);
s32 func_80106FF0_ovl2(Unk80105900 *);
extern Unk80105900 D_80105900;

/* func_801067B4_ovl2 - name: setUpOpeningScene()
 *
 * Gets the scene of overlay 2 ready: makes overlay 1's scene node D_80105900 a plain node at (0, 0, 0)
 * (func_800015B4) and hangs overlay 2's own nodes under it as its children (func_80106FF0_ovl2).
 *
 * Terms:
 *   scene node   a record of one thing in the 3D scene: a transform in a tree, with the vertices and display list
 *                it draws.
 *
 * Worth knowing:
 *   - D_80105900 is the node that overlay 1 draws each frame: func_800DA568_ovl1 hands it to func_80002268.
 *   - Called once, from func_80106804_ovl2 (overlay 2's set-up, entry 0x80106760).
 */
void func_801067B4_ovl2(void) {
    func_800015B4(&D_80105900, 0, 0.0f, 0.0f, 0.0f);
    D_80105900.unk4 = func_80106FF0_ovl2(&D_80105900);
}
#endif
