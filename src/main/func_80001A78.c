#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80001918 */
s32 func_80001918(u8, s32, s32);
#endif
extern u8 D_80043611;

void func_80001A78(s32 arg0, s32 arg1) {
    func_80001918(D_80043611, arg0 & 0xFF, arg1);
}
