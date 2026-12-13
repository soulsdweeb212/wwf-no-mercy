/* func_80003050: hands a frame to the render thread and waits until the thread has taken it. Suggested name:
 * submitFrame(frame).
 *
 *     D_80060B3C = frame;
 *     func_80036E00(&D_80060B00, 0, 1);    osSendMesg: wakes the render thread func_80003138
 *     func_80036CD0(&D_80060B20, 0, 1);    osRecvMesg: waits for its answer
 *
 * When D_80060B3C is not NULL the render thread gives the record the next of its two frame buffers (D_8038F800,
 * D_803C7C00) and does its set-up for the frame (func_8000071C, func_80002730) before it answers; then it draws the
 * meshes (func_80002FA4) while the caller goes on. frame is an 8-byte frame record (func_800015A4). Callers:
 * func_800DA568_ovl1 (&D_801059E0[D_800F2974]) and overlay 4's func_800E1E60 (&D_80158EB0[D_80144CA8]).
 * PortPlanNoMercy.md calls this one of the frame hand-offs. */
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
