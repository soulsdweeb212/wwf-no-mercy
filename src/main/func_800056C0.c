#include "common.h"

/* identical to func_80003D20 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
extern s8 D_80063544[];
extern s8 D_8006353C[];
extern s8 D_80063540[];
/* func_800056C0 - name: initControllers()
 *
 * Once at boot (func_80026888): starts the controllers.
 *   1. Points the first word of each D_8009EDA0[port] at that port's status record in D_80063388.
 *   2. With a short-lived message queue for the serial bus (osSetEventMesg 5 = OS_EVENT_SI), runs func_80034770
 *      (osContInit): it fills D_80063538 (which ports have a controller) and the status records. func_80034A80(4)
 *      is called after it (role not looked up).
 *   3. Makes the game's lasting serial queue D_80063368 and points the serial event at it.
 *   4. For each port: a pak look (func_80005C54); a Rumble Pak found gets an off call; the motor arrays are cleared.
 *   5. Starts the first read (func_80034590) and clears D_8006353A (so func_80005818 works).
 * Returns osContInit's answer.
 *
 * Terms:
 *   - port: one of the N64's four controller sockets, 0 to 3 (controller 1 is port 0).
 *   - read: one time the game fetches the four controllers' buttons and sticks.
 *   - Rumble Pak: the accessory that plugs into a controller and shakes it with a small motor.
 *   - motor call: func_80039890 (__osMotorAccess), the library call that switches a Rumble Pak's motor on (1) or off
 *     (0). It answers 0 when it worked, 4 when the controller did not answer right.
 *   - pak look: func_800399D4 (osMotorInit), the library call that asks a controller whether a Rumble Pak is in it and
 *     fills the pak's record. It answers 0 when one is there.
 *   - the motor arrays, one entry per port: D_8006353B (a bit per port: "the last pak look found a Rumble Pak"),
 *     D_8006353C ("the game wants this motor running", 1 or 0), D_80063544 (the motor's counter: 0 or more = frames it
 *     has run, 0 = start it now; -1 to -3 = it is being stopped), D_80063540 (1 = look for the pak again before each
 *     off call), D_80063398 (the four pak records, 0x68 bytes each).
 */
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
