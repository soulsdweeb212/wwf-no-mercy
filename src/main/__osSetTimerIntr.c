#include "common.h"

s32 __osDisableInt();
void __osRestoreInt(s32);
u32 osGetCount();
void __osSetCompare(u32);
extern u32 __osTimerCounter;

void __osSetTimerIntr(u64 arg0) {
    u64 t;
    s32 s;

    if (arg0 < 0x1D4) {
        arg0 = 0x1D4;
    }
    s = __osDisableInt();
    __osTimerCounter = osGetCount();
    t = __osTimerCounter + arg0;
    __osSetCompare((u32)t);
    __osRestoreInt(s);
}
