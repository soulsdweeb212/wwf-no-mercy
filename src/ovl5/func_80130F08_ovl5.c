#include "common.h"

#ifdef TARGET_PC
/* PC: the fields of the scene (port_decls.h's Ovl5Scene) that this file uses, where Ovl5Scene has them:
 * its page rows and pointers are larger on the PC. */
typedef struct {
    u8 pad0[0x718]; /* N64 +0x000 */
    s32 unk4D4;     /* N64 +0x4D4 */
} Scene;
_Static_assert(offsetof(Scene, unk4D4) == OVL5_SCENE_PC_OFFSET(0x4D4),
               "Scene follows Ovl5Scene");
#else
typedef struct {
    u8 pad0[0x4D4];
    s32 unk4D4;
} Scene;
#endif

#ifndef TARGET_PC /* on PC, port_decls.h declares func_801409D4_ovl5 */
s32 func_801409D4_ovl5(s32, s32, s32, s32, s32, s32);
#endif
void func_801390A8_ovl5(s32, s32, s32, s32, s32, s32, s16, s16, s32, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8013B0D8_ovl5 */
void func_8013B0D8_ovl5(s32, s32, s32, s32, s32, s32, u8 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80108548_ovl5 (group A's section) */
void func_80108548_ovl5(s32, s32);
#endif
s32 func_80130EB8_ovl5(s32);
u8 *func_80130DF0_ovl5(s32, u8 *);
extern u8 D_801507B8;
extern u8 D_801507C6;
extern s32 D_801507B4;

void func_80130F08_ovl5(Scene *arg0) {
    u8 buf[0x20];
    s32 diff;

    if (D_801507B8 == 0) {
        func_801390A8_ovl5(1, 6, 0x100, 0x30, 0x18, 0x18, D_801507C6 / 2 * 2 + 0x49D0, D_801507C6 / 2 * 2 + 0x49CF, -1, -1, 0);
        func_801409D4_ovl5(1, 6, 0, 0x8005, -0x3E8, 0);
        if (++D_801507C6 >= 0x10) {
            D_801507C6 = 0;
        }
    }
    diff = arg0->unk4D4 - D_801507B4;
    if (diff < 0) {
        func_80108548_ovl5(0x404, 0x80);
        D_801507B4 -= func_80130EB8_ovl5(diff);
        func_8013B0D8_ovl5(1, 5, 0x109, 0x50, 0xC, 0xA, func_80130DF0_ovl5(D_801507B4, buf), 5, -0x14, 0, 0x64, 0xE, 0x4A10, 0x4A0F, -1, -1);
        func_801409D4_ovl5(1, 5, 0, 0x8005, 0x3E8, 0);
    }
}
