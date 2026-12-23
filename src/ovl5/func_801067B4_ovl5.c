#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
} Unk80105900;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800015B4 */
void func_800015B4(Unk80105900 *, s32, f32, f32, f32);
#endif
void func_80106830_ovl5(void);
void func_800E18E4_ovl1(void *);
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80105900, overlay 1's root scene node (port.h's SceneNode) */
extern Unk80105900 D_80105900;
#endif
extern s32 D_800F5CF0;

void func_801067B4_ovl5(void) {
    func_800015B4(&D_80105900, 0, 0.0f, 0.0f, 0.0f);
    func_80106830_ovl5();
    func_800E18E4_ovl1(&D_800F5CF0);
}
