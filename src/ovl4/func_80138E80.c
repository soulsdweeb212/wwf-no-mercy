#include "common.h"

typedef struct Timer {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} Timer;

void func_80138E80(Timer *timer, s32 arg1, s32 arg2) {
    timer->unk0 = arg1;
    timer->unk4 = arg2;
    timer->unk8 = 0;
}
