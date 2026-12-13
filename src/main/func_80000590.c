#include "common.h"

/* identical to func_80000580 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80000D38 */
void func_80000D38(void *, s32, s32);
#endif
extern s32 D_80057188;

/* func_80000590: registers a client with the game's scheduler. Suggested name: addSchedulerClient(client, mq).
 *
 *     func_80000D38(&D_80057188, client, mq);    (osScAddClient)
 *
 * D_80057188 is the scheduler (OSSched) that func_800004D0 creates with func_80000A90 (the game's copy of
 * osCreateScheduler); func_80000620 returns its address. func_80000D38 is the game's copy of libultra's osScAddClient
 * (docs/sdk_functions.md): it links the 8-byte client record into the scheduler's list, so that the queue mq gets the
 * scheduler's messages, its retrace message (type 1, at D_80057188 + 0) and its pre-NMI message (type 4, at + 0x20),
 * both set by func_80000A90. Its only caller, func_80001340, registers D_80060AA0 with the queue D_80060AA8
 * (16 messages), which the render thread func_80003138 reads. func_800005BC removes a client again.
 * The comment here used to say "push a message onto the event list", which was wrong. */
#ifdef TARGET_PC
/* PC: both parameters are addresses (the client record and its message queue), s32 on the N64. */
void func_80000590(void *client, void *mq) {
    func_80000D38(&D_80057188, client, mq);
}
#else
void func_80000590(s32 arg0, s32 arg1) {
    func_80000D38(&D_80057188, arg0, arg1);
}
#endif
