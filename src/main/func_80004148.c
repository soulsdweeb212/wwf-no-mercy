#include "common.h"

extern s32 func_8000401C(void *);
extern s32 func_80030560(void *, s32, s32, void *, s32, void *);
extern void osInvalDCache(void *, s32);
extern void func_80036CD0(void *, void *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares the flash page buffer D_80062DA8 */
extern char D_80062DA8[], D_80062FA8[], D_80062FC8[], D_80062FE0[];
extern s32 D_80062DAC;
#else
extern char D_80062FA8[], D_80062FC8[], D_80062FE0[];
#endif

#ifdef TARGET_PC
/* PC: the page read is port_decls.h's FlashPage D_80062DA8; the N64's D_80062DAC is its checksum. */
s32 func_80004148(s32 arg0) {
    s32 ret = -1;
    s16 i;
    if ((u32)(arg0 & 0xFFFF) < 0x3FE) {
        for (i = 0; i < 8; i++) {
            osInvalDCache(&D_80062DA8, sizeof(FlashPage));
            while (func_80030560(D_80062FA8, 0, (s16)arg0, &D_80062DA8, 1, D_80062FC8) != 0) {
            }
            func_80036CD0(D_80062FC8, D_80062FE0, 1);
            if (func_8000401C(&D_80062DA8) == D_80062DA8.checksum) {
                ret = 0;
                break;
            }
        }
    }
    return ret;
}
#else
s32 func_80004148(s32 arg0) {
    s32 ret = -1;
    s16 i;
    if ((u32)(arg0 & 0xFFFF) < 0x3FE) {
        for (i = 0; i < 8; i++) {
            osInvalDCache(D_80062DA8, 0x80);
            while (func_80030560(D_80062FA8, 0, (s16)arg0, D_80062DA8, 1, D_80062FC8) != 0) {
            }
            func_80036CD0(D_80062FC8, D_80062FE0, 1);
            if (func_8000401C(D_80062DA8) == D_80062DAC) {
                ret = 0;
                break;
            }
        }
    }
    return ret;
}
#endif
