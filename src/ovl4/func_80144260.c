#include "common.h"

#ifdef TARGET_PC
/* PC: the code walks on from this byte to the list's end, -1, so it is declared as the list. */
extern s8 D_8014E0AC[4];
#define D_8014E0AC D_8014E0AC[0]
#else
extern s8 D_8014E0AC;
#endif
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
