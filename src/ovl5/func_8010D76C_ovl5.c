#include "common.h"

typedef struct Scene {
    char pad0[0x4C0];
    s32 *unk4C0;
} Scene;

extern s32 D_80150310;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_801409D4_ovl5 */
s32 func_801409D4_ovl5(s32, s32, s32, s32, s32, s32);
#endif

void func_8010D76C_ovl5(Scene *scene) {
    func_801409D4_ovl5(1, D_80150310, 0xF, 5, 0, 3);
    *scene->unk4C0 = -1;
}
