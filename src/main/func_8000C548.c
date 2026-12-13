#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800015B4 */
s32 func_800015B4(s32, s32, s32, s32, f32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800007D4, func_80003C94, func_8000AE78 and func_8000C4FC */
s32 func_8000C4FC();
s32 func_800007D4();
s32 func_80003C94();
s32 func_8000AE78();
#endif
s32 bzero();
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80007F94 and D_80047EA4 */
s32 func_80007F94();
extern u16 *D_80047EA4;
#endif
extern u8 *D_80047124[];

#ifdef TARGET_PC /* on PC, the parameters are the floats: docs/port.md, "port_decls.h" */
void func_8000C548(void *a0, void *a1, s8 a2, f32 a3, f32 a4, f32 a5) {
#else
void func_8000C548(s32 a0, s32 a1, s8 a2, s32 a3, s32 a4, f32 a5) {
#endif
    func_800015B4(a0, a2, a3, a4, a5);
    func_8000C4FC(a1);
}



