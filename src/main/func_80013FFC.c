#include "common.h"

extern s8 D_80076278[];
extern u8 D_80091DB4[];
extern s32 func_80014E44();

s16 func_800159FC(s16 a, s16 b);

typedef struct { u8 flags; u8 pad[0x26f]; } E13FFC;
#ifdef TARGET_PC
/* PC: D_800A8BD4 is the byte at +0x254 of D_800A8980's records, which hold no address and have the N64's layout. */
#define D_800A8BD4 ((E13FFC *)((u8 *)D_800A8980 + 0x254))
#else
extern E13FFC D_800A8BD4[];
#endif
extern f32 D_80076CC0[];
extern f32 D_80076CD0[];
extern s16 D_80076CE0[];
extern s16 D_80076CE8[];

void func_80013FFC(s16 a, f32 b, s16 c) {
    if (D_800A8BD4[a].flags & 2) {
        D_800A8BD4[a].flags |= 4;
        D_80076CD0[a] = b;
        D_80076CE0[a] = c;
        D_80076CE8[a] = c;
        if (D_80076CD0[a] > 0.0f) {
            D_80076CC0[a] = 0.0f;
        } else {
            D_80076CC0[a] = 1.0f;
        }
    }
}
