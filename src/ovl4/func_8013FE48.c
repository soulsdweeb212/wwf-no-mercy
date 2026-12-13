#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_801382BC */
s32 func_801382BC();
#endif
s32 func_80137D90(void *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 and func_8012FFF0 */
s32 func_8012FFF0(void *);
s32 func_800EB6D4(void *, s32);
#endif

s32 func_8013F5D4(u8 *arg0);

void func_8013FE48(u8 *arg0) {
    u8 *o = *(u8 **)(arg0 + 0x2C);
    *(u16 *)(o + 0x8A) &= 0xFF7F;
    func_8012FFF0(*(void **)(arg0 + 0x2C));
    if (func_80137D90(*(void **)(arg0 + 0x2C)) != 0 || (*(u16 *)(*(u8 **)(arg0 + 0x2C) + 0x82) & 4)) {
        if (*(u16 *)(arg0 + 0x20) & 0x4000) {
            func_800EB6D4(*(void **)(arg0 + 0x2C), 0x22);
            *(s32 *)(*(u8 **)(arg0 + 0x2C) + 0x18) = 1;
            return;
        }
        if (*(u16 *)(arg0 + 0x20) & 0x8000) {
            func_800EB6D4(*(void **)(arg0 + 0x2C), 0x50);
            *(s32 *)(*(u8 **)(arg0 + 0x2C) + 0x18) = 1;
            return;
        }
    }
    func_800EB6D4(*(void **)(arg0 + 0x2C), 0x30);
}
