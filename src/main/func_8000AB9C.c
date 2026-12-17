#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares the functions and D_80047E90; the rest is not used on PC */
extern u8 *func_8000B530(void);
extern s32 func_8000A690(void);
extern void func_8001AC44(s32, void *);
extern s32 D_80047E90;
extern u8 D_80097FE0[];
extern u8 D_80097FE2[];
extern u8 func_800F4BAC[];
#endif

#ifdef TARGET_PC
/* PC: the N64 function takes no parameters: its caller's a0 and a1 (an id and a costume) reach func_8000B530
 * unchanged (no instruction before the jal writes them). The PC takes them and passes them on. The packed bytes at
 * +0x31 of the record are an address, an s32 on the N64. */
s8 func_8000AB9C(s32 a, s32 b) {
    u8 buf[0x40];
    u8 *record = func_8000B530(a, b);

    func_8001AC44(record + 0x31, buf);
    return *(s8 *)(buf + 0x3C);
}
#else
s8 func_8000AB9C(void) {
    u8 buf[0x40];
    func_8001AC44((s32)func_8000B530() + 0x31, buf);
    return *(s8 *)(buf + 0x3C);
}



#endif
