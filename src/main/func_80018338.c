/* func_80018338 - name: updateRumbleEffects(paused) (inferred name)
 *
 * Called once a frame by overlay 4's func_800E1E60, with the pause menu's state or'ed with D_801594D0.
 * With 0 it plays the four ports' rumble effects from the table D_80076568 (func_80018480 writes them): when a port's
 * timer runs out it switches between on (bit 0x80 of the count set, func_80005D34, timer = on time) and off (bit
 * cleared, func_80005D64, timer = off time, one round less), until the count is 0. Then func_8001749C (the crowd's
 * looping sound, inferred). With a value that is not 0, the first time, it stops all motors (func_80005DA4(1)).
 * (inferred: not 0 means "paused".) D_80070D00 keeps the last value. */
#include "common.h"

typedef struct { u8 a; u8 b; u8 c; s8 d; } E;
extern s16 D_80070D00;
extern E D_80076568[];
void func_80005D34(s32, u8);
void func_80005D64(s32, u8);
void func_80005DA4(s32);
void func_8001749C(void);

void func_80018338(s16 arg0) {
    u32 i;
    u8 a;
    s32 b;
    E *e;
    if (arg0 != 0) {
        if (D_80070D00 != arg0) {
            func_80005DA4(1);
        }
    } else {
        e = D_80076568;
        for (i = 0; i < 4; i++) {
            a = D_80076568[i].a;
            b = a & 0x7F;
            if (b != 0) {
                if (D_80076568[i].d <= 0) {
                    if (a & 0x80) {
                        D_80076568[i].a = b;
                        D_80076568[i].d = D_80076568[i].c;
                        func_80005D64((s16)i, b);
                        e->a = D_80076568[i].a - 1;
                    } else {
                        D_80076568[i].a = a | 0x80;
                        D_80076568[i].d = D_80076568[i].b;
                        func_80005D34((s16)i, b);
                    }
                } else {
                    e->d = D_80076568[i].d - 1;
                }
            }
            e++;
        }
        func_8001749C();
    }
    D_80070D00 = arg0;
}
