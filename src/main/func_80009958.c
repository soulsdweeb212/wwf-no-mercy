#include "common.h"

s32 func_80007F34(u8 *);
s32 func_80008594(u8 *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80008630 */
s32 func_80008630(u8);
#endif
void bzero(s32 *, s32);

u32 func_80009958(u8 *arg0, u16 arg1, s32 *arg2, s32 arg3) {
    s32 s0, s1;
    s32 s3, s4, s5, s6;
    s32 f;
    s32 *p;
    s32 v;
    s32 stop;

    bzero(arg2, arg3 * 4);
    s6 = 0;
    s5 = 0;
    s4 = 0;
    s3 = 0;
    f = arg1 & 1;
    while (1) {
        s0 = 4;
        switch (*arg0) {
        case 10:
            if (f != 0) {
                s6 = 1;
            } else {
                s0 = 0;
                s3 = 0;
                s5 += 1;
                s1 = 1;
            }
            break;
        case 0x23:
            s1 = 2;
            s0 = func_80008630(arg0[1]);
            break;
        case 0x25:
            s1 = 4;
            if (arg0[1] == 0x25) {
                s0 = func_80008594(arg0, arg1);
                s1 = 2;
            }
            break;
        case 0x24:
            s0 = 0x14;
            s1 = 2;
            break;
        case 0x40:
            s0 = 0;
            s1 = 2;
            break;
        default:
            s0 = func_80008594(arg0, arg1);
            s1 = func_80007F34(arg0);
            break;
        }
#ifdef TARGET_PC
        /* PC: arg2's entry s4; the N64 C forms its address as an s32 sum. */
        p = arg2 + s4;
#else
        p = (s32 *)(s4 * 4 + (s32)arg2);
#endif
        v = (s3 & 0xFFFF) | (s5 << 24);
        *p = v | ((s0 & 0xFF) << 16);
        if (s4 >= arg3) break;
        stop = (*arg0 == 0) | (s6 != 0);
        if (stop) break;
        if (s1 == 1) {
            p[1] = v;
        }
        arg0 += s1;
        s4 += s1;
        s3 += s0;
    }
    return (s3 & 0xFFFF) | (s0 << 16);
}
