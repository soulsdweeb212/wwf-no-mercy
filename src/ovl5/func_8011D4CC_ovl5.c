#include "common.h"

#ifdef TARGET_PC
/* PC: a page row of the scene is port_decls.h's Ovl5Page. */
typedef Ovl5Page Entry;
#else
typedef struct Entry {
    char pad0[4];
    struct Entry *unk4;
} Entry;
#endif
#ifdef TARGET_PC
/* PC: the fields of the scene (port_decls.h's Ovl5Scene) that this file uses, where Ovl5Scene has them:
 * its page rows and pointers are larger on the PC. */
typedef struct {
    char pad0[0x18]; /* N64 +0x000 */
    Entry *unk18;    /* N64 +0x018 */
} Scene;
_Static_assert(offsetof(Scene, unk18) == OVL5_SCENE_PC_OFFSET(0x18),
               "Scene follows Ovl5Scene");
#else
typedef struct Scene {
    char pad0[0x18];
    Entry *unk18;
} Scene;
#endif

void func_8010783C_ovl5(u8);
s32 func_80138EF8_ovl5(void);
#ifdef TARGET_PC
/* PC: the definition's types (group D's section of port_decls.h declares the same): its two values are
 * pointer-wide integers. */
s32 func_801409D4_ovl5(s32 layer, s32 n, s32 op, intptr_t value1, intptr_t value2, s32 which);
#else
s32 func_801409D4_ovl5(s32, s32, s32, s32, s32, s32);
#endif

void func_8011D4CC_ovl5(Scene *scene, s8 *arg1) {
    if (func_80138EF8_ovl5() & 0xFF) {
        func_8010783C_ovl5(0);
        func_801409D4_ovl5(0, 0, 0x10, 0xA, 0, 0);
        func_801409D4_ovl5(0, 0, 0, 0, 0x64, 0);
        func_801409D4_ovl5(0, 8, 0, 0, -0x64, 1);
        func_801409D4_ovl5(0, 0x37, 0, 0x8000, -0x64, 0);
        func_801409D4_ovl5(0, 0x38, 0, 0x8000, -0x64, 0);
        func_801409D4_ovl5(0, 4, 0, 0, 0, 0);
        func_801409D4_ovl5(0, 5, 0, 0, -0x64, 0);
        func_801409D4_ovl5(0, 6, 0, 0, -0x64, 0);
        func_801409D4_ovl5(0, 7, 0, 0, -0x64, 0);
        *arg1 = 0;
        scene->unk18 = scene->unk18->unk4;
    }
}
