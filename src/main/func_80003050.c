/* func_80003050 - name: submitFrame(frame)
 *
 * Hands a finished frame to the drawing thread func_80003138, and waits only until the thread has taken it, not until
 * it is drawn. The thread answers before it draws, so the game can build the next frame meanwhile (what that does:
 * see func_80003138). PortPlanNoMercy.md calls this one of the frame hand-offs.
 *
 *     D_80060B3C = frame;                  frame: an 8-byte frame record (func_800015A4)
 *     func_80036E00(&D_80060B00, 0, 1);    osSendMesg: puts a message in the thread's mailbox, which wakes it
 *     func_80036CD0(&D_80060B20, 0, 1);    osRecvMesg: waits for the thread's answer
 *
 * Callers: func_800DA568_ovl1 (&D_801059E0[D_800F2974]) and overlay 4's func_800E1E60 (&D_80158EB0[D_80144CA8]). */
#include "common.h"

s32 func_80036CD0(s32 *, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80036E00 */
s32 func_80036E00(s32 *, s32, s32);
#endif
extern s32 D_80060B00;
extern s32 D_80060B20;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80060B3C */
extern s32 D_80060B3C;
#endif

#ifdef TARGET_PC
/* PC: arg0 is the address of a frame record, an s32 on the N64. */
void func_80003050(void *arg0) {
#else
void func_80003050(s32 arg0) {
#endif
    D_80060B3C = arg0;
    func_80036E00(&D_80060B00, 0, 1);
    func_80036CD0(&D_80060B20, 0, 1);
}
