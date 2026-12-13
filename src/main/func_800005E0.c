#include "common.h"

/* identical to func_800005D0 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80000F8C and func_80036E00 */
s32 func_80000F8C();
s32 func_80036E00(s32, s32, s32);
#endif

/* func_800005E0: hands a graphics task to the graphics task thread. Suggested name: sendGfxTask(task).
 *
 *     func_80036E00(func_80000F8C(), task, 1);    (osSendMesg(&D_8005D448, task, OS_MESG_BLOCK))
 *
 * task is an OSScTask (the layout of libultra's sched.h) inside one of the two display-list buffers D_8005D8E0[]; the
 * only caller, func_80002DE4, fills it in first. The queue (func_80000F8C) is the one the graphics task thread
 * func_800010F4 waits on: that thread runs the task on the RSP, waits for the RSP and the RDP, shows the task's frame
 * buffer when its flags ask for it (0x40), and sends the task's done message. OS_MESG_BLOCK only means that the call
 * waits while the queue (8 messages) is full. The comment here used to say "the current event queue", which did not
 * say which queue. */
void func_800005E0(s32 arg0) {
    func_80036E00(func_80000F8C(), arg0, 1);
}
