#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares D_8007EC60 */
extern u8 D_8007EC60[];
#endif
extern s16 *D_8004FC48[];
extern s8 D_8004FD94[];

void func_8001F1F0(s32 arg0);

void func_8001F264(s32 arg0);

void func_80018888(u8 *arg0, s8 *arg1) {
    s8 *c = D_8004FD94;
    s16 *dst = (s16 *)(arg0 + 0x1E0);
    s16 *src = D_8004FC48[arg1[0x33]];
    if (dst != 0) {
        if (src != 0) {
            if (*c != 0) {
                do {
                    s16 v = *src;
                    if (v != 0) {
                        *dst = v;
                    } else {
                        *dst = 0;
                    }
                    c += 1;
                    src += 1;
                    dst += 2;
                } while (*c != 0);
            }
        }
    }
}
