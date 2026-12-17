#include "common.h"

#ifdef TARGET_PC
/* PC: the N64 function takes no parameters, but nothing in it writes a0 or a1 before its jal, so its caller's two
 * arguments (func_8010F794_ovl2 passes a path and a point) reach func_8010EF5C_ovl2 unchanged. The PC takes them and
 * passes them on. */
s32 func_8010EFA0_ovl2(s32 path, s32 point) {
    PathPoint *found = func_8010EF5C_ovl2(path, point);
    return found->flags & 0xF0;
}
#else
typedef struct Src {
    char pad0[4];
    u16 unk4;
} Src;

Src *func_8010EF5C_ovl2();

s32 func_8010EFA0_ovl2(void) {
    return func_8010EF5C_ovl2()->unk4 & 0xF0;
}
#endif
