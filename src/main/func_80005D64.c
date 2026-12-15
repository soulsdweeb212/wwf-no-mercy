#include "common.h"

/* identical to func_800043CC in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
extern s8 D_8006353C[];
extern s8 D_80063544[];
extern s8 D_8006353C[];
extern s8 D_800484F8[];
extern s8 D_80063544[];

f32 func_80003CF0(f32 x);
void func_8000439C(s16 i);

/* func_80005D64 - name: stopRumble(port)
 * Lets the port's Rumble Pak motor go: if it was wanted, D_8006353C[port] = 0 and its counter D_80063544 = -1, so the
 * next three reads of func_80005818 switch it off. */
void func_80005D64(s16 i) {
    if (D_8006353C[i] == 1) {
        D_8006353C[i] = 0;
        D_80063544[i] = -1;
    }
}

