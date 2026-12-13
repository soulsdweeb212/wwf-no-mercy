#include "common.h"

/* identical to func_80007B08 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000093C */
s32 func_8000093C(s32);
#endif

/* Reset two allocation groups in arg0: clear the s16 counters at +4/+6 and release
 * and clear the pointer at +0, then the same at +0xC/+0xE and +8. */
void func_80010938(void *arg0) {
    *(s16 *)((s8 *)arg0 + 6) = 0;
    *(s16 *)((s8 *)arg0 + 4) = 0;
    func_8000093C(*(s32 *)((s8 *)arg0 + 0));
    *(s32 *)((s8 *)arg0 + 0) = 0;
    *(s16 *)((s8 *)arg0 + 0xE) = 0;
    *(s16 *)((s8 *)arg0 + 0xC) = 0;
    func_8000093C(*(s32 *)((s8 *)arg0 + 8));
    *(s32 *)((s8 *)arg0 + 8) = 0;
}
