#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB5E0 */
s32 func_800EB5E0();
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB760 */
s32 func_800EB760(s32);
#endif

#ifdef TARGET_PC
/* PC: arg0 is an address, and the callers pass a second argument, which the N64 function does not name: it stays in
 * a1, which nothing writes before the first jal, and func_800EB5E0 stores it at +0x14. The PC takes it and passes it
 * on. */
void func_800EB704(void *arg0, s32 arg1) {
    func_800EB5E0(arg0, arg1);
    func_800EB760(arg0);
}
#else
void func_800EB704(s32 arg0) {
    func_800EB5E0();
    func_800EB760(arg0);
}
#endif
