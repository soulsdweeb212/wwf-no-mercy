#include "common.h"

typedef struct MusChannel {
    char pad0[0xCE];
    u8 unkCE;
    u8 unkCF;
    u8 unkD0;
    s8 unkD1;
    char padD2[6];
    u8 unkD8;
} MusChannel;

f32 func_80028E1C(MusChannel *chan) {
    if (--chan->unkD0 == 0) {
        if (chan->unkD1 == 0) {
            chan->unkD1 = chan->unkD8;
            chan->unkD0 = chan->unkCE;
        } else {
            chan->unkD1 = 0;
            chan->unkD0 = chan->unkCF;
        }
    }
    return chan->unkD1;
}
