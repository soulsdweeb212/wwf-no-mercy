/* func_80018480 - name: setRumbleEffect(port, count, onFrames, offFrames) (inferred names)
 *
 * Writes one port's rumble effect into the table D_80076568 (4 bytes per port: count, on time, off time, timer), which
 * func_80018338 then plays: the motor on for onFrames, off for offFrames, count times. A port of -1 is skipped. When
 * D_800A10CC[port] is set (inferred: a stronger rumble setting), the effect grows: a count of 2 or more gets one more
 * round and one more frame on and off; a count of 0 or 1 gets two more rounds.
 * Its caller is func_80017780 (inferred: a man's sound effect, with its rumble), which overlay 4 calls from 31 places,
 * so a match does use the Rumble Pak. */
#include "common.h"

extern s16 D_80048178[];
extern u8 D_800A946E;
extern u8 D_800A10CC[];
extern u8 D_8004FD18[];
extern s8 D_8004FDE8[];
struct E { s8 a, b, c, d; };
extern struct E D_80076568[];

s16 func_800181F4(void);

void func_80018480(s8 arg0, u8 arg1, s8 arg2, s8 arg3) {
    s8 v;
    if (arg0 >= 0) {
        v = arg1 & 0x7F;
        if (D_800A10CC[arg0] != 0) {
            if (v >= 2) {
                v = v + 1;
                arg2 = arg2 + 1;
                arg3 = arg3 + 1;
            } else {
                v = v + 2;
            }
        }
        D_80076568[arg0].a = v;
        D_80076568[arg0].b = arg2;
        D_80076568[arg0].c = arg3;
        D_80076568[arg0].d = 0;
    }
}


