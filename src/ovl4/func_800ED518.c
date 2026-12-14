#include "common.h"

#define F(p, t, o) (*(t *)((u8 *)(p) + (o)))
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801128C8 */
extern s32 func_801128C8(void *, s32, s32);
#endif

s32 func_800ED518(u8 *arg0, u8 *arg1) {
    arg1[0xF0] = 0;
    arg0[0xF0] = 0;
#ifdef TARGET_PC
    /* PC: both fields hold a 4-byte handle for the address. */
    if ((F(SLOT_TO_PTR(F(arg1, u32, 0x310)), s32, 0x20) & 1) && (F(SLOT_TO_PTR(F(arg0, u32, 0x2E4)), s32, 0x34) & 0x1000)
        && ((arg0[0xEE] & 4) || !(arg1[0xEE] & 4))) {
#else
    if ((F(F(arg1, void *, 0x310), s32, 0x20) & 1) && (F(F(arg0, void *, 0x2E4), s32, 0x34) & 0x1000) && ((arg0[0xEE] & 4) || !(arg1[0xEE] & 4))) {
#endif
#ifdef TARGET_PC /* on PC, both are addresses */
        if (func_801128C8((struct Man *)arg0, (struct Man *)arg1, 8) != 0) {
#else
        if (func_801128C8(arg0, (s32)arg1, 8) != 0) {
#endif
            arg0[0xF0] = 2;
            return 1;
        }
        return 0;
    }
    return 0;
}
