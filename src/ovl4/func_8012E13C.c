#include "common.h"

s32 func_8012E11C(s32);

#ifdef TARGET_PC
/* PC: the N64 function returns nothing, but func_8012E11C, its last call, leaves its result in v0, and the callers read
 * it there: in the asm only the epilogue follows that jal. The PC returns it. */
s32 func_8012E13C(s32 arg0, s32 arg1) {
    return func_8012E11C(arg0 + arg1);
}
#else
void func_8012E13C(s32 arg0, s32 arg1) {
    func_8012E11C(arg0 + arg1);
}
#endif
