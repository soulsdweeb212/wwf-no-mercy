#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F83C and func_8012F848 */
s32 func_8012F83C();
s32 func_8012F848(s32, s32, s32);
#endif

void func_8012F980(s32 arg0, s32 arg1, s32 arg2) {
    func_8012F83C();
    func_8012F848(arg0, arg1, arg2);
}