#include "common.h"

/* identical to func_800043CC in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
extern s8 D_8006353C[];
extern s8 D_80063544[];
extern s8 D_8006353C[];
extern s8 D_800484F8[];
extern s8 D_80063544[];

/* Absolute value of x. */
f32 func_80003CF0(f32 x);

/* Mark slot i active. */
void func_8000439C(s16 i);

/* Deactivate slot i and invalidate its cached value. */
void func_80005D64(s16 i) {
    if (D_8006353C[i] == 1) {
        D_8006353C[i] = 0;
        D_80063544[i] = -1;
    }
}

/* Initialize the four slots with the given kind byte. */
