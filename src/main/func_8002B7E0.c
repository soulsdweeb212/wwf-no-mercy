#include "common.h"

/* identical to func_80015ECC in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
typedef struct {
    u8 pad0[0x58];
    s32 f58;
    s32 f5C;
    u8 pad60[0x50];
    s32 fB0;
    s32 fB4;
    u8 padB8[0x25];
    u8 fDD;
    u8 padDE[0x1B];
    u8 fF9;
    u8 fFA;
} Nw15468Obj;

/* Snapshots the object's saved position/volume fields into its shadow copies. */
void func_80015468(Nw15468Obj *p);

typedef struct {
    u8 pad0[0x50];
    u64 f50;
    u64 f58;
    u8 pad60[0x10];
    u64 f70;
    u8 pad78[0x42];
    u16 fBA;
    u8 padBC[0x16];
    u16 fD2;
    u16 fD4;
    u8 padD6[9];
    u8 fDF;
    u8 fE0;
    u8 padE1[2];
    u8 fE3;
    u8 fE4;
    u8 fE5;
} Nw15068Obj;

/* Recomputes the audio stream's target time (+0x70) from its current/base time
 * and the +0xD2/+0xD4 offsets (or saturates when +0xBA is 0x7FFF), and copies
 * the rate fields into their shadow bytes. */
void func_80015068(Nw15068Obj *p);

/* Fills arg2 bytes at arg0 with arg1. */
void func_8002B7E0(u8 *arg0, u8 arg1, s32 arg2) {
    s32 i;

    for (i = arg2 - 1; i != -1; i--) {
        *arg0 = arg1;
        arg0++;
    }
}

/* Copies arg2 bytes from arg0 to arg1. */
