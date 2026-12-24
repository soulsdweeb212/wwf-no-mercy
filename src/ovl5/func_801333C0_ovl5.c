#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 3 uses 0x801507E0 for a variable of its own; overlay 5's is D_801507E0_ovl5. */
#define D_801507E0 D_801507E0_ovl5
#endif

#ifdef TARGET_PC
/* PC: the fields of the scene (port_decls.h's Ovl5Scene) that this file uses, where Ovl5Scene has them:
 * its page rows and pointers are larger on the PC. */
typedef struct {
    char pad0[0x708]; /* N64 +0x000 */
    s32 unk4C4;       /* N64 +0x4C4 */
    s32 unk4C8;       /* N64 +0x4C8 */
} Obj;
_Static_assert(offsetof(Obj, unk4C4) == OVL5_SCENE_PC_OFFSET(0x4C4) &&
                   offsetof(Obj, unk4C8) == OVL5_SCENE_PC_OFFSET(0x4C8),
               "Obj follows Ovl5Scene");
#else
typedef struct Obj {
    char pad0[0x4C4];
    s32 unk4C4;
    s32 unk4C8;
} Obj;
#endif

extern s32 D_801507E0;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_801409D4_ovl5 */
s32 func_801409D4_ovl5(s32, s32, s32, s32, s32, s32);
#endif

void func_801333C0_ovl5(Obj *obj) {
    s32 i;

    func_801409D4_ovl5(0, 0, 0x12, 5, 0, 0);
    func_801409D4_ovl5(0, 8, 0, 0x80, 0, 1);
    func_801409D4_ovl5(0, 0x37, 0, 0x80, 0, 0);
    func_801409D4_ovl5(0, 0x38, 0, 0x80, 0, 0);
    func_801409D4_ovl5(0, 0xA, 0, 0x80, 0x64, 0);
    func_801409D4_ovl5(0, 4, 0, 0x80, 0, 0);
    func_801409D4_ovl5(0, 5, 0, 0x80, 0, 0);
    func_801409D4_ovl5(0, 6, 0, 0x80, 0, 0);
    func_801409D4_ovl5(0, 7, 0, 0x80, 0, 0);
    func_801409D4_ovl5(1, 0, 0xF, 5, 0, 0);
    func_801409D4_ovl5(1, 1, 0xF, 5, 0, 0);
    func_801409D4_ovl5(1, 2, 0xF, 5, 0, 0);
    for (i = 0; i < 0x24; i++) {
        func_801409D4_ovl5(1, i + 3, 0xF, 5, 0, 0);
    }
    func_801409D4_ovl5(1, 0x27, 0xF, 5, 0, 3);
    func_801409D4_ovl5(1, 0x2C, 0xF, 5, 0, 3);
    func_801409D4_ovl5(1, 0x2F, 0x12, 5, 0, 0);
    func_801409D4_ovl5(1, 0x31, 0x12, 5, 0, 0);
    func_801409D4_ovl5(1, 0x30, 0x12, 5, 0, 0);
    func_801409D4_ovl5(1, 0x32, 0x12, 5, 0, 0);
    func_801409D4_ovl5(1, 0x36, 0x12, 5, 0, 0);
    obj->unk4C4 = 0x80;
    obj->unk4C8 = 0x80;
    D_801507E0 = 6;
}
