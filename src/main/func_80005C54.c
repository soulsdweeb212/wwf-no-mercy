#include "common.h"

/* identical to func_800042BC in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
extern u8 D_80063538;
extern u8 D_8006353B;
extern u16 D_80063388[];
extern u8 D_80063368[];
extern u8 D_80063398[];
s32 func_800399D4(void *, void *, s16);
void func_80005D64(s16);

/* func_80005C54 - name: lookForRumblePak(port)
 *
 * Clears the port's bit in D_8006353B ("has a Rumble Pak"). If the port is in use (D_80063538) and its controller has
 * a socket for a pak (bit 0x4 of the type in its status record D_80063388, the library's CONT_JOYPORT), it does a pak
 * look. Answer 0: the bit is set again, and if the pak is new (the bit was clear before) func_80005D64 lets its motor
 * go. Every other answer means "no Rumble Pak".
 * (An older comment here said it saves something to the pak. It does not: nothing is written, it only looks.)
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
