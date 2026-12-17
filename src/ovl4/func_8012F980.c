#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F83C and func_8012F848 */
s32 func_8012F83C();
s32 func_8012F848(s32, s32, s32);
#endif

#ifdef TARGET_PC
/* PC: arg0 is the address of a record, which an s32 cannot hold on PC. On the N64 it is still in a0 at the call of
 * func_8012F83C, which takes it there (no instruction before that jal writes a0); the PC passes it. */
void func_8012F980(void *arg0, s32 arg1, s32 arg2) {
    func_8012F83C(arg0);
    func_8012F848(arg0, arg1, arg2);
#else
void func_8012F980(s32 arg0, s32 arg1, s32 arg2) {
    func_8012F83C();
    func_8012F848(arg0, arg1, arg2);
#endif
}
