#include "common.h"

#ifdef TARGET_PC
/* PC: the N64 function returns nothing, but its last call leaves its result in f0 and no later instruction writes f0,
 * so the callers read it there. The PC returns it. */
f32 func_80011270(f32);

f32 func_80011324(f32 arg0, f32 arg1) {
    return func_80011270(arg1 - arg0);
}
#else
s32 func_80011270(f32);

void func_80011324(f32 arg0, f32 arg1) {
    func_80011270(arg1 - arg0);
}
#endif
