#include "common.h"

s32 func_800EC880(void *, s32);
s32 func_800EC8EC(void *, void *);
s32 func_800ED6E8(void *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80112074 */
s32 func_80112074(void *, void *);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8011D05C */
s32 func_8011D05C(void *, s8);
#endif
s32 func_80130180(void *);
extern f64 D_80151A40;

void func_80139E74(u8 *arg0) {
#ifdef TARGET_PC
    /* PC: the field at +0x310 holds a handle. */
    func_8011D05C(arg0, *((s8 *)SLOT_TO_PTR(*(u32 *)(arg0 + 0x310)) + 0x18));
#else
    func_8011D05C(arg0, *(s8 *)(*(u8 **)(arg0 + 0x310) + 0x18));
#endif
    if (func_80130180(arg0) != 0) {
        func_800EC880(arg0, 0x19);
        func_800EC8EC(arg0, arg0);
        if (arg0[0xEA] & 0x80) {
            *(s8 *)(arg0 + 0x326) = (s8)(s32)((f64)*(s8 *)(arg0 + 0x326) * D_80151A40);
        }
        func_80112074(arg0, arg0);
    }
    func_800ED6E8(arg0);
}
