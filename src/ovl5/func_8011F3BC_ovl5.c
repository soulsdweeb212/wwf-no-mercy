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

extern s32 D_80150640;

void func_8010783C_ovl5(u8);
void func_80121CE4_ovl5(u8);
s32 func_80138EF8_ovl5(void);

void func_8011F3BC_ovl5(Scene *scene) {
    scene->unk4C4 = 0x80;
    if (func_80138EF8_ovl5() & 0xFF) {
        func_8010783C_ovl5(0);
        func_80121CE4_ovl5(0);
        D_80150640 = 5;
    }
}
