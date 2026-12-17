#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800173C0 (an s32, which it cuts to 16 bits itself) */
s32 func_800173C0(s16);
#endif
void func_80027884(s32, s32);

/* func_801182BC_ovl2 - name: playSound(id)
 *
 * Starts the sound id (func_800173C0) and lowers the volume of two of them, 0x415 and 0x41F, to 0x50
 * (func_80027884, libmus's MusHandleSetVolume).
 *
 * Worth knowing:
 *   - The N64 passes id cut to 16 bits (this file declares func_800173C0 with an s16); func_800173C0 takes an s32
 *     and cuts it to 16 bits itself, so the cut changes nothing.
 */
void func_801182BC_ovl2(s32 arg0) {
    s32 v = 0x80;
    s32 h = func_800173C0(arg0);

    switch (arg0) {
    case 0x415:
    case 0x41F:
        v = 0x50;
        break;
    }
    if (v != 0x80) {
        func_80027884(h, v);
    }
}
