/* func_80000F8C: returns the address of the graphics task thread's command queue. Suggested name: getGfxTaskQueue().
 *
 * D_8005D448 is the second of the six message queues in D_8005D410 (0x38 bytes each: the OSMesgQueue, then room for
 * its 8 messages), which func_80000A90 creates. The graphics task thread func_800010F4 waits on it (it computes the
 * address as D_8005D528 - 0xE0) for the OSScTask records it runs. The only caller is func_800005E0, which sends the
 * tasks of func_80002DE4 there. Like func_80000620 it has the three instructions of osScGetCmdQ with another address
 * (docs/sdk_functions.md); it is game code, in the same object file as the game's copy of the scheduler. */
#include "common.h"

extern s32 D_8005D448;

s32 *func_80000F8C(void) {
    return &D_8005D448;
}
