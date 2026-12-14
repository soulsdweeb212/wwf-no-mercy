#include "common.h"

extern u8 *D_8015A6F0;
extern u8 *D_8016B8E8;
extern u32 D_8014D1F8[];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EBA84 and func_800FCEB4 */
s32 func_800FCEB4(s32);
s32 func_800EBA84(void *, s32, s32, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8010EEE8 */
s32 func_8010EEE8(void *, s32, s32);
#endif
s32 func_8012F660(void *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
s32 func_8012F848(void *, s32, s32);
#endif

void func_8010A9F4(void);

void func_8010EC90(u8 *a) {
#ifdef TARGET_PC /* on PC, the field holds a 4-byte handle */
    u8 *s = SLOT_PTR(u8, *(u32 *)(a + 0x2C));
#else
    u8 *s = *(u8 **)(a + 0x2C);
#endif
    switch (*(s32 *)(s + 0x18)) {
    case 0:
        func_8010EEE8(s, *(s16 *)(s + 0xCC), 0);
        func_8012F848(s, 0x2F17, 0);
        if (func_800EBA84(s, D_8014D1F8[*(s16 *)(s + 0xCC)], 0x155, 0) != 0) {
            *(s32 *)(s + 0x18) = *(s32 *)(s + 0x18) + 1;
        }
        break;
    case 1:
        func_8012F660(a, 0x46);
        break;
    }
}
