#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80142E24 */
s32 func_80142E24(u8 *a);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 */
void func_800EB6D4(void *, s32);
#endif

#ifdef TARGET_PC
/* PC: the address fields of the two records hold handles. This gives the address behind the one at +off. */
static u8 *addr_at(u8 *rec, s32 off) {
    return SLOT_TO_PTR(*(u32 *)(rec + off));
}

#endif
s32 func_80143060(u8 *a) {
    u8 *p;
    u8 *q;
    s32 id;
    s32 m;

    if (!(*(u16 *)(a + 0x22) & 2)) return 0;
#ifdef TARGET_PC
    p = addr_at(a, 0x2C);
    q = addr_at(p, 0x348);
#else
    p = *(u8 **)(a + 0x2C);
    q = *(u8 **)(p + 0x348);
#endif
    if (!(*(u16 *)(q + 0x28) & 0x40)) return 0;
    m = *(u16 *)(a + 0x20) & 0xF00;
    if (!(*(u16 *)(q + 0x26) & m)) return 0;
    if (p[0xEF] & 1) {
        s32 t = func_80142E24(p);
        id = 0x8E;
#ifdef TARGET_PC
        if (t == 3 && !(*(u16 *)(addr_at(addr_at(a, 0x2C), 0x348) + 0x26) & 0x10)) {
#else
        if (t == 3 && !(*(u16 *)(*(u8 **)(*(u8 **)(a + 0x2C) + 0x348) + 0x26) & 0x10)) {
#endif
            id = 0x8D;
        }
    } else {
        id = 0x91;
    }
#ifdef TARGET_PC
    func_800EB6D4(addr_at(a, 0x2C), id);
#else
    func_800EB6D4(*(void **)(a + 0x2C), id);
#endif
    return 1;
}
