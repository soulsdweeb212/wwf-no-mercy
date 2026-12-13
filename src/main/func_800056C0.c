#include "common.h"

/* identical to func_80003D20 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
extern s8 D_80063544[];
extern s8 D_8006353C[];
extern s8 D_80063540[];
/* func_800056C0: controller subsystem bring-up. Points the four per-seat
 * records at their seat descriptors, initialises and starts the controller
 * read queue paired with D_80063368, runs the controller-presence scan
 * (func_80034770) and sends the "detect" message, then clears the
 * per-seat state flags, tears the temporary seats down and returns the scan
 * result. */
typedef struct {
    void *p;
    s32 f4;
    s32 f8;
} Nw2Rec6E178;

extern Nw2Rec6E178 D_8009EDA0[4];
extern s32 D_80063388[];
extern u8 D_80063368[];
extern u8 D_80063380[];
extern u8 D_80063398[];
extern s8 D_80063538;
extern s8 D_8006353A;
extern u8 D_8006353B;
extern s8 D_8006353C[];
extern s8 D_80063540[];
extern s8 D_80063544[];

void func_80036B60(void *, void *, s32);
void func_80036F30(s32, void *, s32);
s32 func_80034770(void *, void *, void *);
void func_80034A80(s32);
void func_80005C54(s16);
void func_80039890(void *, s32);
void func_80034590(void *);

s32 func_800056C0(void) {
    s32 queue[6];
    s32 msg[2];
    s32 ret;
    u32 i;

#ifndef TARGET_PC /* not on PC: a pointer does not fit the 12-byte entry, and no file that the port compiles reads it */
    for (i = 0; i < 4; i++) {
        D_8009EDA0[i].p = &D_80063388[i];
    }
#endif
    func_80036B60(queue, msg, 1);
    func_80036F30(5, queue, 1);
    ret = func_80034770(queue, &D_80063538, D_80063388);
    func_80034A80(4);
    func_80036B60(&D_80063368, &D_80063380, 1);
    func_80036F30(5, &D_80063368, 0);
    D_8006353B = 0;
    for (i = 0; i < 4; i++) {
        func_80005C54((s16)i);
        if ((D_8006353B >> i) & 1) {
            func_80039890(&D_80063398[i * 0x68], 0);
        }
        D_80063544[i] = 0;
        D_8006353C[i] = 0;
        D_80063540[i] = 0;
    }
    func_80034590(&D_80063368);
    D_8006353A = 0;
    return ret;
}
