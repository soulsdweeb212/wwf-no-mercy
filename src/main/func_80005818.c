/* func_80005818 - name: readControllers(mode)
 *
 * Once a frame: takes the answers of the read it started at the end of its previous call, works out each port's
 * buttons, and drives the Rumble Pak motors. Then it starts the next read.
 *
 *   1. Waits for the read (D_80063368's message), keeps a copy of the old answers, and copies the new ones into
 *      D_80063350 with func_80034618 (osContGetReadData). The jal is at 0x8000589C; at 0x800058A4, right after it,
 *      D_80063350 holds the read. Then D_80063538 (the ports the game uses) is set from D_80063539 (func_80005BD8).
 *   2. mode 1 (with D_80043612 = 0): only asks which controllers are plugged in (func_800344F0 starts the query,
 *      inferred; func_80034570, osContGetQuery, puts the answer into D_80063388), no motors and no pak look (inferred: used before a long load).
 *   3. Otherwise the motors, for each port. With a Rumble Pak (D_8006353B bit):
 *        - wanted and counter 0 or more: switch the motor on when the counter is 0, then count up every frame;
 *        - counter below 0 (being stopped, wanted or not): an off call, with a pak look first if D_80063540 is 1;
 *          the counter goes one lower, and after the third off call (below -3) back to 0, with D_80063540 = 0.
 *          An off call that answers 4 is tried again next frame (the counter does not move). Other answers are
 *          ignored.
 *      Without a Rumble Pak only a motor that is being stopped with D_80063540 = 1 gets its pak look and off call.
 *      So a motor wanted right after func_80005DA4 first gets three off calls, then the on call. While D_80043612 is
 *      not 0, every read stops all motors (func_80005DA4(1)).
 *      Then one pak look per read, for ports 0, 1, 2, 3 in turn (func_80005C54, counter D_80043660), and every fifth
 *      read a query of the plugged controllers instead (into D_80063388). So a controller plugged in or pulled out
 *      reaches the game a few reads later.
 *   4. Starts the next read (func_80034590, osContStartReadData).
 *   5. For each port into D_8009EDA0[port]: the held buttons, the newly pressed ones, the released ones and the stick.
 *      All zero for a port whose read has an error or that is not in D_80063538.
 *
 * The whole function does nothing while D_8006353A is 1.
 *
 * Worth knowing:
 *   - The buttons the game uses in a frame were sampled at the end of the previous call. A match of N frames makes
 *     N + 3 reads (func_800D9990 calls this once per pass of its loop and three more times after it); the read made
 *     when F frames have been handed over is the one frame F + 1 is computed with. Seen read for read in the original
 *     game in Project64, and in the PC port.
 *   - Writing four answers into D_80063350 at 0x800058A4 is enough to play the game from an emulator script
 *     (notes/pj64/Scripts/nm_lockstep.js does it): everything below computes from D_80063350.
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
#include "common.h"

typedef struct OSContPad {
    u16 button;
    s8 stick_x;
    s8 stick_y;
    u8 errno;
} OSContPad;
typedef struct S68 {
    char pad0[0x68];
} S68;
typedef struct PadState {
    char pad0[4];
    u16 button;
    u16 press;
    u16 release;
    s8 x;
    s8 y;
} PadState;
extern s16 D_80043612;
extern s8 D_80043660;
extern OSContPad D_80063350[4];
extern s32 D_80063368;
extern s32 D_80063388;
extern S68 D_80063398[4];
extern u8 D_80063538;
extern u8 D_80063539;
extern s8 D_8006353A;
extern u8 D_8006353B;
extern s8 D_8006353C[4];
extern s8 D_80063540[4];
extern s8 D_80063544[4];
extern PadState D_8009EDA0[4];
void func_80005C54(s32);
void func_80005D64(s16);
void func_80005DA4(s32);
void func_800344F0(s32 *);
void func_80034570(s32 *);
void func_80034590(s32 *);
void func_80034618(OSContPad *);
void func_80036CD0(s32 *, s32, s32);
s32 func_80039890(S68 *, s32);
void func_800399D4(s32 *, S68 *, s32);

void func_80005818(s16 arg0) {
    OSContPad prev[4];
    u32 i;
    u16 t;
    u16 b;
    PadState *p;

    if (D_8006353A != 1) {
        func_80036CD0(&D_80063368, 0, 1);
        for (i = 0; i < 4; i++) {
            prev[i] = D_80063350[i];
        }
        func_80034618(D_80063350);
        if (D_80063538 != D_80063539) {
            D_80063538 = D_80063539;
        }
        if (arg0 == 1 && D_80043612 == 0) {
            func_800344F0(&D_80063368);
            func_80036CD0(&D_80063368, 0, 1);
            func_80034570(&D_80063388);
        } else {
            if (D_80043612 != 0) {
                func_80005DA4(1);
            }
            for (i = 0; i < 4; i++) {
                if ((D_8006353B >> i) & 1) {
                    if (D_8006353C[i] != 0) {
                        if (D_80063544[i] >= 0) {
                            if (D_80063544[i] == 0) {
                                func_80039890(&D_80063398[i], 1);
                            }
                            if (D_80063544[i] >= 0) {
                                D_80063544[i]++;
                            } else {
                                func_80005D64(i);
                            }
                            continue;
                        }
                    } else if (D_80063544[i] >= 0) {
                        continue;
                    }
                    if (D_80063540[i] == 1) {
                        func_800399D4(&D_80063368, &D_80063398[i], i);
                    }
                    if (func_80039890(&D_80063398[i], 0) == 4) {
                        continue;
                    }
                } else {
                    if (D_80063544[i] >= 0) {
                        continue;
                    }
                    if (D_80063540[i] != 1) {
                        continue;
                    }
                    func_800399D4(&D_80063368, &D_80063398[i], i);
                    func_80039890(&D_80063398[i], 0);
                }
                do {
                    D_80063544[i]--;
                    if (D_80063544[i] < -3) {
                        D_80063540[i] = 0;
                        D_80063544[i] = 0;
                    }
                } while (0);
            }
            if (D_80043660 < 4) {
                func_80005C54(D_80043660++);
            } else {
                func_800344F0(&D_80063368);
                func_80036CD0(&D_80063368, 0, 1);
                func_80034570(&D_80063388);
                D_80043660 = 0;
            }
        }
        func_80034590(&D_80063368);
        for (i = 0; i < 4; i++) {
            p = &D_8009EDA0[i];
            if (D_80063350[i].errno != 0 || !((D_80063538 >> i) & 1)) {
                p->button = 0;
                p->press = 0;
                p->release = 0;
                p->x = 0;
                p->y = 0;
            } else {
                b = D_80063350[i].button;
                t = b ^ prev[i].button;
                p->button = b;
                p->press = t & D_80063350[i].button;
                p->release = t & prev[i].button;
                p->x = D_80063350[i].stick_x;
                p->y = D_80063350[i].stick_y;
            }
        }
    }
}
