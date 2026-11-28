#include "common.h"

/* identical to func_80022FD0 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
extern u8 D_800A8758;
s32 func_80036CD0(s32, void *, s32);
void func_800346B4(void);
s32 func_80037290(s32, void *);
void func_80037394(void);
void func_80037400(void);
extern u8 D_8009ECD0[];
extern u8 D_800A8758;

/* Reads the controllers: if the previous packet is not already buffered it
 * issues the read command and waits on the queue, then retrieves the response.
 * Returns the read result. */
s32 func_80034590(s32 arg0) {
    s32 temp_v0;

    func_80037394();
    if (D_800A8758 != 1) {
        func_800346B4();
        func_80037290(1, D_8009ECD0);
        func_80036CD0(arg0, 0, 1);
    }
    temp_v0 = func_80037290(0, D_8009ECD0);
    D_800A8758 = 1;
    func_80037400();
    return temp_v0;
}
