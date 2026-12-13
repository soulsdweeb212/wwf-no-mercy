#include "common.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct Man {
    char pad0[0x82];
    u16 unk82;
    char pad84[0x4C];
    s16 unkD0;
    char padD2[0x2A];
    Vec3 unkFC;
    char pad108[0x180];
    Vec3 unk288;
    char pad294[0xC];
    Vec3 unk2A0;
} Man;
typedef struct Tri Tri;
extern Tri D_80147E38;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F050 */
s32 func_8012F050(Vec3 *, Vec3 *, Tri *, Vec3 *, f32 *, s32);
#endif

s32 func_80139D80(Man *arg0, Man *arg1) {
    if (arg1->unk82 & 0x40) {
        Vec3 top = arg0->unk2A0;
        Vec3 bottom = arg0->unk2A0;

        top.y = 10000.0f;
        bottom.y = -10000.0f;
        if (func_8012F050(&top, &bottom, &D_80147E38, NULL, NULL, 0)) {
            arg0->unk82 = 0x40;
            arg0->unk288.y = (90.0 - (arg0->unkFC.y - 23.7)) / (f32)arg0->unkD0;
            return 1;
        }
    }
    return 0;
}
