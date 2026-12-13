/* func_80000620: returns the address of the game's scheduler. Suggested name: getScheduler().
 *
 * D_80057188 is the OSSched that func_800004D0 creates with func_80000A90 (the game's copy of osCreateScheduler);
 * func_80000590 and func_800005BC add clients to it and remove them. The only caller, func_80003420 (the sound
 * set-up), puts the address in the third word of the configuration it passes to func_80026F60 (MusInitialize), the
 * field that libmus's musConfig calls sched. docs/sdk_functions.md notes that the function has the three instructions
 * of osScGetCmdQ with another address; it is game code. */
#include "common.h"

extern s32 D_80057188;

s32 *func_80000620(void) {
    return &D_80057188;
}
