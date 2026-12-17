#include "common.h"

/* identical to func_8000DE40 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80047EB0 */
extern s16 D_80047EB0;
#endif

/* func_80015D2C - name: setColourMode(colour)
 *
 * Sets the grey mode D_80047EB0: 1 (grey) when the low 16 bits of colour are 0, else 0. In grey mode the palettes
 * loaded by func_8000D688 are turned grey (func_8000C674).
 *
 * Worth knowing:
 *   - func_800DA2EC_ovl1 passes 1 (grey mode off).
 */
void func_80015D2C(s32 arg0) {
    if ((arg0 << 0x10) == 0) {
        D_80047EB0 = 1;
        return;
    }
    D_80047EB0 = 0;
}
