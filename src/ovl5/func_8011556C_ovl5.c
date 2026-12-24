#include "common.h"

#ifdef TARGET_PC
/* PC: the fields of the scene (port_decls.h's Ovl5Scene) that this file uses, where Ovl5Scene has them:
 * its page rows and pointers are larger on the PC. */
typedef struct {
    char pad0[0x720]; /* N64 +0x000 */
    s32 unk4DC;       /* N64 +0x4DC */
    s16 unk4E0[1];    /* N64 +0x4E0 */
} Scene;
_Static_assert(offsetof(Scene, unk4DC) == OVL5_SCENE_PC_OFFSET(0x4DC) &&
                   offsetof(Scene, unk4E0) == OVL5_SCENE_PC_OFFSET(0x4E0),
               "Scene follows Ovl5Scene");
#else
typedef struct {
    char pad0[0x4DC];
    s32 unk4DC;
    s16 unk4E0[1];
} Scene;
#endif

u8 *func_8011B518_ovl5(s32, u8 *, s32, s16 *);
s32 func_80036AD0(u8 *, u8 *, ...);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801390A8_ovl5 */
void func_801390A8_ovl5(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
#endif
void func_8013AB54_ovl5(s32, s32, s32, s32, s32, s32, u8 *, s32, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800D9AB0_ovl1 (it returns 0, 1 or 2, so the tests agree) */
u8 func_800D9AB0_ovl1(s32, s32, s32);
#endif
extern u8 D_8014BDC4[];   /* "%s" */

s32 func_8011556C_ovl5(s32 arg0, s32 arg1, Scene *arg2) {
    u8 name[0x20];
    u8 text[0x20];

    func_8011B518_ovl5(arg1, name, arg2->unk4DC, arg2->unk4E0);
    func_80036AD0(text, D_8014BDC4, &name[1]);
    func_801390A8_ovl5(2, arg0, 0, 0, 0x64, 0xE, 0x4A12, 0x4A11, -1, -1, 0);
    func_8013AB54_ovl5(2, arg0 + 6, 0, 0, 0xA, 0xE, text, 5, arg0, -1);
    return func_800D9AB0_ovl1(2, name[0], 0) == 1;
}
