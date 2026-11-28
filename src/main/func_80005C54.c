#include "common.h"

/* identical to func_800042BC in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
extern u8 D_80063538;
extern u8 D_8006353B;
extern u16 D_80063388[];
extern u8 D_80063368[];
extern u8 D_80063398[];
s32 func_800399D4(void *, void *, s16);
void func_80005D64(s16);

/* Save pak bank arg0: clear its dirty bit in D_8006353B, and if the bank is
 * present and allowed to save, write it to the pak. On success, if the bank
 * wasn't already saved, run func_80005D64 and mark it saved. */
void func_80005C54(s16 arg0) {
    u8 saved;
    u32 bit;

    saved = D_8006353B;
    bit = 1 << arg0;
    D_8006353B = saved & ~bit;
    if (((s32)D_80063538 >> arg0) & 1) {
        if (D_80063388[arg0 * 2] & 4) {
            if (func_800399D4(D_80063368, D_80063398 + arg0 * 0x68, arg0) == 0) {
                if (!(((s32)saved >> arg0) & 1)) {
                    func_80005D64(arg0);
                }
                D_8006353B |= bit;
            }
        }
    }
}
