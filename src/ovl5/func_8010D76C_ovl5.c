#include "common.h"

#ifdef TARGET_PC
/* PC: the fields of the scene (port_decls.h's Ovl5Scene) that this file uses, where Ovl5Scene has them:
 * its page rows and pointers are larger on the PC. */
typedef struct {
    char pad0[0x700]; /* N64 +0x000 */
    s32 *unk4C0;      /* N64 +0x4C0 */
} Scene;
_Static_assert(offsetof(Scene, unk4C0) == OVL5_SCENE_PC_OFFSET(0x4C0),
               "Scene follows Ovl5Scene");
#else
typedef struct Scene {
    char pad0[0x4C0];
    s32 *unk4C0;
} Scene;
#endif

extern s32 D_80150310;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_801409D4_ovl5 */
s32 func_801409D4_ovl5(s32, s32, s32, s32, s32, s32);
#endif

void func_8010D76C_ovl5(Scene *scene) {
    func_801409D4_ovl5(1, D_80150310, 0xF, 5, 0, 3);
    *scene->unk4C0 = -1;
}
