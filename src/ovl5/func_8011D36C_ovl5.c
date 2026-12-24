#include "common.h"

#ifdef TARGET_PC
/* PC: the fields of the scene (port_decls.h's Ovl5Scene) that this file uses, where Ovl5Scene has them:
 * its page rows and pointers are larger on the PC. */
typedef struct {
    char pad0[0x708]; /* N64 +0x000 */
    s32 unk4C4;       /* N64 +0x4C4 */
} Scene;
_Static_assert(offsetof(Scene, unk4C4) == OVL5_SCENE_PC_OFFSET(0x4C4),
               "Scene follows Ovl5Scene");
#else
typedef struct Scene {
    char pad0[0x4C4];
    s32 unk4C4;
} Scene;
#endif

#ifdef TARGET_PC
/* PC: the definition's types (group D's section of port_decls.h declares the same): its two values are
 * pointer-wide integers. */
s32 func_801409D4_ovl5(s32 layer, s32 n, s32 op, intptr_t value1, intptr_t value2, s32 which);
#else
s32 func_801409D4_ovl5(s32, s32, s32, s32, s32, s32);
#endif

void func_8011D36C_ovl5(Scene *scene, s8 *arg1) {
    func_801409D4_ovl5(0, 0, 0x12, 5, 0, 0);
    func_801409D4_ovl5(0, 8, 0, 0x80, 0, 1);
    func_801409D4_ovl5(0, 0x37, 0, 0x80, 0, 0);
    func_801409D4_ovl5(0, 0x38, 0, 0x80, 0, 0);
    func_801409D4_ovl5(0, 0xA, 0, 0x80, 0x64, 0);
    func_801409D4_ovl5(0, 4, 0, 0x80, 0, 0);
    func_801409D4_ovl5(0, 5, 0, 0x80, 0, 0);
    func_801409D4_ovl5(0, 6, 0, 0x80, 0, 0);
    func_801409D4_ovl5(0, 7, 0, 0x80, 0, 0);
    func_801409D4_ovl5(0, 0, 0xF, 5, 0, 4);
    scene->unk4C4 = 0x80;
    *arg1 = 8;
}
