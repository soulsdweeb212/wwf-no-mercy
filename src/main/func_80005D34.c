#include "common.h"

/* identical to func_8000439C in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
extern s8 D_8006353C[];
extern s8 D_8006353C[];
extern s8 D_800484F8[];
extern s8 D_800484FC[];

f32 func_80003CF0(f32 x);

/* func_80005D34 - name: startRumble(port)
 * Asks for the port's Rumble Pak motor: D_8006353C[port] = 1 ("wanted"), if it was 0. func_80005818 switches the motor
 * on at its next read when the motor's counter D_80063544 is 0. */
void func_80005D34(s16 i) {
    if (D_8006353C[i] == 0) {
        D_8006353C[i] = 1;
    }
}

