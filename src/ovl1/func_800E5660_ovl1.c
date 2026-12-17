#include "common.h"

s32 func_800E4BA4_ovl1();
s32 func_800E4BC8_ovl1();
s32 func_800E4BEC_ovl1();
#ifndef TARGET_PC /* on PC, port_decls.h declares these three functions */
s32 func_800E4E1C_ovl1(s32);
s32 func_800E547C_ovl1();
s32 func_800E54D8_ovl1(s32);
#endif
s32 func_800E5534_ovl1();
extern s32 D_80104BC8;

/* func_800E5660_ovl1 - name: pakSaveNew(channel)
 *
 * Saves to a new file: builds the image (func_800E5534_ovl1), selects the pak (func_800E4E1C_ovl1 with channel 0),
 * creates the file (func_800E54D8_ovl1) and writes the image (func_800E547C_ovl1). Returns 0 or the libultra error.
 *
 * Worth knowing:
 *   - It always selects channel 0; the N64 passes channel to func_800E54D8_ovl1, which takes nothing.
 */
#ifdef TARGET_PC
/* PC: func_800E54D8_ovl1 takes no parameter (its definition), so the PC does not pass it the arg0 that the N64 code
 * passes and it never reads. func_800E54D8_ovl1 and func_800E547C_ovl1 return their results here (port_decls.h). */
s32 func_800E5660_ovl1(s32 arg0) {
    s32 err;
    s32 err2;

    (void)arg0; /* not used: see above */
    func_800E5534_ovl1();
    func_800E4BA4_ovl1();
    err = func_800E4E1C_ovl1(0);
    D_80104BC8 = err;
    if (err == 0) {
        err2 = func_800E54D8_ovl1();
        D_80104BC8 = err2;
        if (err2 == 0) {
            D_80104BC8 = func_800E547C_ovl1();
        }
    }
    func_800E4BC8_ovl1();
    func_800E4BEC_ovl1();
    return D_80104BC8;
}
#else
s32 func_800E5660_ovl1(s32 arg0) {
    s32 err;
    s32 err2;

    func_800E5534_ovl1();
    func_800E4BA4_ovl1();
    err = func_800E4E1C_ovl1(0);
    D_80104BC8 = err;
    if (err == 0) {
        err2 = func_800E54D8_ovl1(arg0);
        D_80104BC8 = err2;
        if (err2 == 0) {
            D_80104BC8 = func_800E547C_ovl1();
        }
    }
    func_800E4BC8_ovl1();
    func_800E4BEC_ovl1();
    return D_80104BC8;
}
#endif
