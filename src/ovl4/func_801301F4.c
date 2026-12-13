#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E13C */
extern s32 func_8012E13C(s32, s32, void *);
#endif
extern s16 D_8014DAC0[];

s32 func_801301F4(u8 *arg0, s32 *arg1) {
    s16 v;
    s16 *p = D_8014DAC0;
    for (;; p++) {
        v = *p;
        if (v == 0) {
            if (arg1 != NULL) {
                *arg1 = *(s32 *)(arg0 + 0x10C);
            }
            return 0;
        }
        if (*(s16 *)(arg0 + 0xA6) == v) {
            if (arg1 != NULL) {
#ifdef TARGET_PC
                /* PC: the N64 call passes arg0 in a2 too, which neither func_8012E13C nor func_8012E11C, its only
                 * call, reads. */
                *arg1 = func_8012E13C(*(s32 *)(arg0 + 0x10C), *(s32 *)(arg0 + 0x2E8));
#else
                *arg1 = func_8012E13C(*(s32 *)(arg0 + 0x10C), *(s32 *)(arg0 + 0x2E8), arg0);
#endif
            }
            return 1;
        }
    }
}
