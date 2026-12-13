#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800FCEB4 */
s32 func_800FCEB4();
#endif
extern s32 *D_8015A6F0;

void func_800FCF74(s32 arg0) {
    if (*D_8015A6F0 != arg0) {
#ifdef TARGET_PC /* on PC, the argument is passed: on the N64, arg0 is still in a0 at the call */
        func_800FCEB4(arg0);
#else
        func_800FCEB4();
#endif
    }
}
