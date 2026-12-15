#include "common.h"

/* D_8008D2A0: the next sound handle. Set to 1 by func_80026F60 (the sound set-up at boot, called by func_80003420)
 * and only counted up after that: by this function, func_8002985C and func_80029A04, once per effect started. So the
 * handles of a second match are not those of the first, for example the crowd's looping sound D_800484E4 (func_8001749C);
 * this is the last thing that makes a second match's log differ from the first's (measured on the PC). */
#define F(p, t, o) (*(t *)((u8 *)(p) + (o)))
void func_80029470();
extern s32 D_8008D2A0;

s32 func_800297AC(void *a, void *b, s32 c, s32 d, s32 e, s32 f) {
    s32 t, n;
    func_80029470();
    n = D_8008D2A0;
    F(a, s16, 0xA6) = c;
    F(a, void *, 0x78) = b;
    F(a, s16, 0x9E) = d;
    F(a, s16, 0xB0) = e;
    F(a, s32, 0x44) = n;
    F(a, s32, 0x48) = f;
    t = F(b, s32, 0x10);
    D_8008D2A0 = n + 1;
    if (t != 0) {
        F(a, s32, 0x7C) = t;
    }
    n = F((u8 *)b + (c << 3), s32, 0x18);
    F(a, s32, 0x80) = n;
    F(a, s32, 4) = n;
    return F(a, s32, 0x44);
}

