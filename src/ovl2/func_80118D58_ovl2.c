#include "common.h"

#ifdef TARGET_PC
/* PC: the record is port_decls.h's ScenePicture, whose node (port.h's SceneNode) is longer on the PC, so its fields
 * lie further on; this file writes its fields +0xE6 and +0xE9, which have the same names and types there. */
typedef ScenePicture Unk80118D58;
#else
typedef struct {
    u8 pad0[0xE6];
    s16 unkE6;
    u8 unkE8;
    u8 unkE9;
} Unk80118D58;
#endif

void func_80118D58_ovl2(Unk80118D58 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    if (arg3 == 0 || arg2 < arg3) {
        arg0->unkE6 = arg2;
    } else if (arg2 >= arg4) {
        arg0->unkE6 = (arg2 - arg4 + 2) | (arg1 << 12);
        if (arg2 - arg4 >= 8) {
            arg0->unkE9 = 3;
        }
    } else {
        arg0->unkE6 = (arg2 & 1) | (arg1 << 12);
    }
}
