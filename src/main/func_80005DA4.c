#include "common.h"

/* identical to func_8000440C in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
extern s8 D_8006353C[];
extern s8 D_80063540[];
extern s8 D_80063544[];
extern s8 D_8006353C[];
extern s8 D_80063540[];
extern s8 D_80063544[];

/* Absolute value of x. */
f32 func_80003CF0(f32 x);

/* Mark slot i active. */
void func_8000439C(s16 i);

/* Deactivate slot i and invalidate its cached value. */
void func_800043CC(s16 i);

/* Initialize the four slots with the given kind byte. */
void func_80005DA4(s8 arg0) {
    u32 i;
    for (i = 0; i < 4; i++) {
        D_8006353C[i] = 0;
        D_80063540[i] = arg0;
        D_80063544[i] = -1;
    }
}
