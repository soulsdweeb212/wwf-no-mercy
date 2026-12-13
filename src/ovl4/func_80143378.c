#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C928 */
s32 func_8012C928(void *, s32, s32, s32);
#endif
s32 func_8012F660(void *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
s32 func_8012F848(void *, s32, s32);
#endif
void func_80141880(void *, s32);

void func_80143378(u8 *a) {
    func_8012C928(*(void **)(a + 0x2C), 0x40800000, 0, 0xFFFFE);
    func_8012F848(*(void **)(a + 0x2C), 0x3066, 3);
    if (*(s16 *)(*(u8 **)(a + 0x2C) + 0xA4) == 3) {
        func_80141880(*(void **)(a + 0x2C), 1);
    }
    func_8012F660(a, 0);
}
