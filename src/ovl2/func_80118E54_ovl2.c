#include "common.h"

#ifdef TARGET_PC
/* PC: the record is port_decls.h's ScenePicture, whose node (port.h's SceneNode) is longer on the PC, so its fields
 * lie further on; this file reads +0xEE and writes +0xE0 and +0xE2, which have the same names and types there. */
typedef ScenePicture Unk80118E54;
#else
typedef struct {
    u8 pad0[0xE0];
    s16 unkE0;
    s16 unkE2;
    u8 padE4[0xA];
    s16 unkEE;
} Unk80118E54;
#endif

f32 func_80034EF0(f32);
f32 func_80036460(f32);

void func_80118E54_ovl2(Unk80118E54 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    f32 s = func_80036460(arg0->unkEE * (3.14159 / 1800));
    f32 c = func_80034EF0(arg0->unkEE * (3.14159 / 1800));
    f32 x = arg3 * c + arg4 * s;
    f32 y = arg4 * c - arg3 * s;

    x *= 1.5f;
    arg0->unkE2 = arg2 + y;
    arg0->unkE0 = arg1 + x;
}
