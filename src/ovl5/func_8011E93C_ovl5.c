#include "common.h"

typedef struct { s8 pad0[0x308]; s32 unk308; } Sub;
#ifdef TARGET_PC
/* PC: the fields of the scene (port_decls.h's Ovl5Scene) that this file uses, where Ovl5Scene has them:
 * its page rows and pointers are larger on the PC. */
typedef struct {
    s8 pad0[0x6F8]; /* N64 +0x000 */
    Sub *sub;       /* N64 +0x4BC */
    s32 *unk4C0;    /* N64 +0x4C0 */
    s32 unk4C4;     /* N64 +0x4C4 */
} Work;
_Static_assert(offsetof(Work, sub) == OVL5_SCENE_PC_OFFSET(0x4BC) &&
                   offsetof(Work, unk4C0) == OVL5_SCENE_PC_OFFSET(0x4C0) &&
                   offsetof(Work, unk4C4) == OVL5_SCENE_PC_OFFSET(0x4C4),
               "Work follows Ovl5Scene");
#else
typedef struct {
    s8 pad0[0x4BC];
    Sub *sub;
    s32 *unk4C0;
    s32 unk4C4;
} Work;
#endif

#ifdef TARGET_PC
/* PC: the definition's types (group D's section of port_decls.h declares the same): its two values are
 * pointer-wide integers. */
s32 func_801409D4_ovl5(s32 layer, s32 n, s32 op, intptr_t value1, intptr_t value2, s32 which);
#else
s32 func_801409D4_ovl5(s32, s32, s32, s32, s32, s32);
#endif
extern s32 D_80150640;

void func_8011E93C_ovl5(Work *arg0) {
    func_801409D4_ovl5(0, 0, 0x12, 5, 0, 0);
    func_801409D4_ovl5(0, 8, 0, 0x80, 0, 1);
    func_801409D4_ovl5(0, 0x37, 0, 0x80, 0, 0);
    func_801409D4_ovl5(0, 0x38, 0, 0x80, 0, 0);
    func_801409D4_ovl5(0, 0xA, 0, 0x80, 0x64, 0);
    func_801409D4_ovl5(0, 4, 0, 0x80, 0, 0);
    func_801409D4_ovl5(0, 5, 0, 0x80, 0, 0);
    func_801409D4_ovl5(0, 6, 0, 0x80, 0, 0);
    func_801409D4_ovl5(0, 7, 0, 0x80, 0, 0);
    D_80150640 = 2;
    arg0->unk4C4 = 0x80;
    arg0->sub->unk308 = 0x80;
}
