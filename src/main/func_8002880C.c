#include "common.h"

typedef struct MusVoice {
    char pad0[0x1C];
} MusVoice;                             /* 0x1C */
typedef struct MusChannel {
    char pad0[8];
    s32 unk8;
    char padC[0xBD];
    u8 unkC9;
} MusChannel;

extern MusVoice *D_8008D288;

void func_8002E160(MusVoice *, s32);
void func_8002E1F0(MusVoice *);

void func_8002880C(MusChannel *chan, s32 n) {
    if (chan->unkC9 != 0) {
        func_8002E1F0(&D_8008D288[n]);
    }
    chan->unkC9 = 1;
    func_8002E160(&D_8008D288[n], chan->unk8);
    chan->unk8 = 0;
}
