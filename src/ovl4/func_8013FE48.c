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

#ifdef TARGET_PC
/* PC: the task's address fields hold handles. This gives the address behind the one at +off. */
static u8 *addr_at(u8 *rec, s32 off) {
    return SLOT_TO_PTR(*(u32 *)(rec + off));
}

#endif
void func_8013FE48(u8 *arg0) {
#ifdef TARGET_PC
    u8 *o = addr_at(arg0, 0x2C);
#else
    u8 *o = *(u8 **)(arg0 + 0x2C);
#endif
    *(u16 *)(o + 0x8A) &= 0xFF7F;
#ifdef TARGET_PC
    func_8012FFF0(addr_at(arg0, 0x2C));
    if (func_80137D90(addr_at(arg0, 0x2C)) != 0 || (*(u16 *)(addr_at(arg0, 0x2C) + 0x82) & 4)) {
#else
    func_8012FFF0(*(void **)(arg0 + 0x2C));
    if (func_80137D90(*(void **)(arg0 + 0x2C)) != 0 || (*(u16 *)(*(u8 **)(arg0 + 0x2C) + 0x82) & 4)) {
#endif
        if (*(u16 *)(arg0 + 0x20) & 0x4000) {
#ifdef TARGET_PC
            func_800EB6D4(addr_at(arg0, 0x2C), 0x22);
            *(s32 *)(addr_at(arg0, 0x2C) + 0x18) = 1;
#else
            func_800EB6D4(*(void **)(arg0 + 0x2C), 0x22);
            *(s32 *)(*(u8 **)(arg0 + 0x2C) + 0x18) = 1;
#endif
            return;
        }
        if (*(u16 *)(arg0 + 0x20) & 0x8000) {
#ifdef TARGET_PC
            func_800EB6D4(addr_at(arg0, 0x2C), 0x50);
            *(s32 *)(addr_at(arg0, 0x2C) + 0x18) = 1;
#else
            func_800EB6D4(*(void **)(arg0 + 0x2C), 0x50);
            *(s32 *)(*(u8 **)(arg0 + 0x2C) + 0x18) = 1;
#endif
            return;
        }
    }
#ifdef TARGET_PC
    func_800EB6D4(addr_at(arg0, 0x2C), 0x30);
#else
    func_800EB6D4(*(void **)(arg0 + 0x2C), 0x30);
#endif
}
