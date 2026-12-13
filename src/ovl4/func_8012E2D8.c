#include "common.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct Man {
    char pad0[0x10C];
    s32 unk10C;
    char pad110[0x10];
    Vec3 unk120;
} Man;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EA9C */
s32 func_8012EA9C(Vec3 *, Vec3 *);
#endif
s32 func_8012E294(s32, s32);
s32 func_8012E0DC(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E13C */
s32 func_8012E13C(s32, s32);
#endif

#ifdef TARGET_PC
u16 func_8012E2D8(void *arg0, void *arg1) {
    /* PC: port_decls.h declares the records void *, because each caller has types of its own for them. */
    Man *a = arg0;
    Man *b = arg1;
#else
u16 func_8012E2D8(Man *a, Man *b) {
#endif
    s32 angle = func_8012EA9C(&a->unk120, &b->unk120);
    u16 flags = 0;

    if (func_8012E0DC(func_8012E294(a->unk10C, angle)) <= 0x400) {
        flags |= 1;
    } else {
        flags |= 2;
    }
    if (func_8012E0DC(func_8012E294(b->unk10C, func_8012E13C(angle, 0x800))) <= 0x400) {
        flags |= 4;
    } else {
        flags |= 8;
    }
    return flags;
}
