#include "common.h"

extern s8 D_8014E0AC;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80144098 */
s32 func_80144098(void *, s32);
#endif
u8 func_801445F8(u32 a, s32 b, s32 c);
void func_80144260(u8 *a) {
    s8 *p;
    s32 r;
    s32 e;
    if (D_8014E0AC != -1) {
        e = -1;
        r = 0;
        p = &D_8014E0AC;
        do {
            r = func_80144098(a + (*p * 12 + 0x114), 0);
            if (r != e) {
                p++;
                func_801445F8(*(s16 *)(a + 0x9E), r, 3);
                return;
            }
        } while (*++p != r);
    }
}
