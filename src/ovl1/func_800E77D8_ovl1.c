#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800082A8 and func_80008350 */
void func_800082A8(u16, u8, s32, s32 *);
u16 func_80008350(u8, s32, s32 *);
#endif
extern u8 D_800F6B6C[];

#ifdef TARGET_PC
/* PC: the packed bytes are an address, an s32 on the N64 (port_decls.h). Each of the 0xB0 values is packed as its
 * low bits (as many as the first byte of its 5-byte row of D_800F6B6C says), then its top three bits. */
void func_800E77D8_ovl1(u16 *values, u8 *packed, s32 write) {
    s32 bitPos;
    u16 *value;
    u8 *row;
    u16 *end;

    value = values;
    row = D_800F6B6C;
    end = values + 0xB0;
    bitPos = 0;
    do {
        if (write != 0) {
            func_800082A8(*value, *row, packed, &bitPos);
        } else {
            *value = func_80008350(*row, packed, &bitPos);
        }
        if (write != 0) {
            func_800082A8(*value >> 13, 3, packed, &bitPos);
        } else {
            *value |= (func_80008350(3, packed, &bitPos) & 7) << 13;
        }
        value++;
        row += 5;
    } while (value < end);
}
#else
void func_800E77D8_ovl1(u16 *arg0, s32 arg1, s32 arg2) {
    s32 sp10;
    u16 *q;
    u8 *p;

    q = arg0;
    p = D_800F6B6C;
    sp10 = 0;
    do {
        if (arg2 != 0) {
            func_800082A8(*q, *p, arg1, &sp10);
        } else {
            *q = func_80008350(*p, arg1, &sp10);
        }
        if (arg2 != 0) {
            func_800082A8(*q >> 13, 3, arg1, &sp10);
        } else {
            *q |= (func_80008350(3, arg1, &sp10) & 7) << 13;
        }
        q++;
        p += 5;
    } while ((s32) q < (s32) (arg0 + 0xB0));
}
#endif
