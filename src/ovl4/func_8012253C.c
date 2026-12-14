#include "common.h"

#ifdef TARGET_PC
/* PC: D_80146990 is a table of pairs, and D_80146992 is the second value of its first pair. A variable of its own would
 * be other memory. */
extern s16 D_80146990[];
#define D_80146992 (D_80146990 + 1)
#else
extern s16 D_80146990;
extern s16 D_80146992[];
#endif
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
#ifdef TARGET_PC
    if (D_80146990[0] != -1) {
#else
    if (D_80146990 != -1) {
#endif
        m = -1;
#ifdef TARGET_PC
        p = D_80146990;
#else
        p = &D_80146990;
#endif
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
