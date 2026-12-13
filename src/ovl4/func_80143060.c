#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80142E24 */
s32 func_80142E24(u8 *a);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 */
void func_800EB6D4(void *, s32);
#endif

s32 func_80143060(u8 *a) {
    u8 *p;
    u8 *q;
    s32 id;
    s32 m;

    if (!(*(u16 *)(a + 0x22) & 2)) return 0;
    p = *(u8 **)(a + 0x2C);
    q = *(u8 **)(p + 0x348);
    if (!(*(u16 *)(q + 0x28) & 0x40)) return 0;
    m = *(u16 *)(a + 0x20) & 0xF00;
    if (!(*(u16 *)(q + 0x26) & m)) return 0;
    if (p[0xEF] & 1) {
        s32 t = func_80142E24(p);
        id = 0x8E;
        if (t == 3 && !(*(u16 *)(*(u8 **)(*(u8 **)(a + 0x2C) + 0x348) + 0x26) & 0x10)) {
            id = 0x8D;
        }
    } else {
        id = 0x91;
    }
    func_800EB6D4(*(void **)(a + 0x2C), id);
    return 1;
}
