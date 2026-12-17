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

void func_801067B4_ovl2(void) {
    func_800015B4(&D_80105900, 0, 0.0f, 0.0f, 0.0f);
    D_80105900.unk4 = func_80106FF0_ovl2(&D_80105900);
}
#endif
