#include "common.h"

/* identical to func_8000440C in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
extern s8 D_8006353C[];
extern s8 D_80063540[];
extern s8 D_80063544[];
extern s8 D_8006353C[];
extern s8 D_80063540[];
extern s8 D_80063544[];

f32 func_80003CF0(f32 x);
void func_8000439C(s16 i);
void func_800043CC(s16 i);

/* func_80005DA4 - name: stopAllRumble(lookAgain)
 * Lets all four Rumble Pak motors go: not wanted (D_8006353C = 0), counter -1 (three off calls follow, func_80005818),
 * and D_80063540 = lookAgain (1: look for the pak again before each off call, so a pak plugged in meanwhile is
 * stopped too).
 * Callers: func_800D9990 (the match) with 0 at its start, with 1 after its loop, and with 1 at two places inside it,
 * one right after a move to another area such as backstage, one when func_800EE0B8 answers not 0 (with a fade to
 * black; role not looked up);
 * func_80018338 with 1 when its argument changes to a value that is not 0 (inferred: the pause); func_80005818 with 1
 * on every read while D_80043612 is not 0. */
void func_80005DA4(s8 arg0) {
    u32 i;
    for (i = 0; i < 4; i++) {
        D_8006353C[i] = 0;
        D_80063540[i] = arg0;
        D_80063544[i] = -1;
    }
}
