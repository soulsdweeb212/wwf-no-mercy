#include "common.h"

s32 func_8012E1CC(s32);

#ifdef TARGET_PC
/* PC: the N64 function returns nothing, but func_8012E1CC, its last call, leaves its result in v0, and callers read it
 * there: in the asm only the epilogue follows that jal. The PC returns it. */
s32 func_8012E198(s32 arg0) {
    return func_8012E1CC(arg0 + 0x800);
}
#else
void func_8012E198(s32 arg0) {
    func_8012E1CC(arg0 + 0x800);
}
#endif
