#include "common.h"

extern s16 D_80146990;
extern s16 D_80146992[];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E040 */
s32 func_8012E040(s32, s32, s32);
#endif
s32 func_8012253C(u8 *arg0) {
    s32 a1 = *(s16 *)(arg0 + 0xAE);
    s16 *p;
    s32 i;
    s32 m;
    if (a1 == 0x64 && !(arg0[0xEE] & 4)) {
        a1 = 0x63;
    }
    if (D_80146990 != -1) {
        m = -1;
        p = &D_80146990;
        i = 0;
        do {
            if (p[0] >= a1) {
#ifdef TARGET_PC /* on PC, only the argument that func_8012E040 reads: neither it nor func_8012DFF4 reads a1 or a2 */
                return func_8012E040(*(s16 *)((u8 *)D_80146992 + i));
#else
                return func_8012E040(*(s16 *)((u8 *)D_80146992 + i), a1, m);
#endif
            }
            p += 2;
            i += 4;
        } while (p[0] != m);
    }
    return 0;
}
