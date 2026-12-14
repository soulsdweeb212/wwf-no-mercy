#include "common.h"

/* identical to func_8000E644 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
extern u8 D_80076568[];
#ifdef TARGET_PC
/* PC: these names are inside the object at D_80076568. Variables of their own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through that object. */
#define D_80076569 (D_80076568 + 0x1)
#define D_8007656A (D_80076568 + 0x2)
#define D_8007656B (D_80076568 + 0x3)
#else
extern u8 D_80076569[];
extern u8 D_8007656A[];
extern u8 D_8007656B[];
#endif
extern u8 D_8009ED20[];
extern u8 D_800A10CC[];

/* Clears the four per-entity sound descriptor/slot bytes and their enable
 * flags. */
void func_80018258(void) {
    u32 i, j;

    for (i = 0, j = 0; i < 4; j += 4, i++) {
        D_80076568[j] = 0;
        D_80076569[j] = 0;
        D_8007656A[j] = 0;
        D_8007656B[j] = 0;
        D_8009ED20[i] = 0;
        D_800A10CC[i] = 0;
    }
}
