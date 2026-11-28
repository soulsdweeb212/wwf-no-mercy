#include "common.h"

/* identical to func_80021190 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
extern u8 D_800A8758;
s32 func_80036CD0(s32, void *, s32);
void func_800349C0(s32);
s32 func_80037290(s32, void *);
void func_80037394(void);
void func_80037400(void);
extern u8 D_8009ECD0[];
extern u8 D_800A8758;

/* Reads the controllers with the buffer reset (func_800349C0) first: issues the
 * command and waits, then retrieves the response. Returns the read result. */
s32 func_800344F0(s32 arg0) {
    s32 temp_v0;

    func_80037394();
    if (D_800A8758 != 0) {
        func_800349C0(0);
        func_80037290(1, D_8009ECD0);
        func_80036CD0(arg0, 0, 1);
    }
    temp_v0 = func_80037290(0, D_8009ECD0);
    D_800A8758 = 0;
    func_80037400();
    return temp_v0;
}
