#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C928 */
s32 func_8012C928(void *, s32, s32, s32);
#endif
s32 func_8012F660(void *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
s32 func_8012F848(void *, s32, s32);
#endif
void func_80141880(void *, s32);

#ifdef TARGET_PC
/* PC: the task's address fields hold handles. This gives the address behind the one at +off. */
static u8 *addr_at(u8 *rec, s32 off) {
    return SLOT_TO_PTR(*(u32 *)(rec + off));
}

#endif
void func_80143378(u8 *a) {
#ifdef TARGET_PC
    /* PC: 0x40800000 is the bits of 4.0f, which the N64 passes in a1. The PC must pass the float itself. */
    func_8012C928(addr_at(a, 0x2C), 4.0f, 0, 0xFFFFE);
#else
    func_8012C928(*(void **)(a + 0x2C), 0x40800000, 0, 0xFFFFE);
#endif
#ifdef TARGET_PC
    func_8012F848(addr_at(a, 0x2C), 0x3066, 3);
    if (*(s16 *)(addr_at(a, 0x2C) + 0xA4) == 3) {
        func_80141880(addr_at(a, 0x2C), 1);
#else
    func_8012F848(*(void **)(a + 0x2C), 0x3066, 3);
    if (*(s16 *)(*(u8 **)(a + 0x2C) + 0xA4) == 3) {
        func_80141880(*(void **)(a + 0x2C), 1);
#endif
    }
    func_8012F660(a, 0);
}
