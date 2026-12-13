#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 */
extern void func_800EB6D4();
#endif

void func_800ED6E8(u8 *p) {
    s8 c;
    p[0xE2] = p[0x2EF];
    c = p[0xE2];
    switch (c) {
    case 0: case 1: case 2: case 13: case 49:
        *(u16 *)(p + 0x8A) |= 0x10;
        func_800EB6D4(p, 0x30);
        break;
    case 3:
        func_800EB6D4(p, 0x33);
        break;
    case 4:
        func_800EB6D4(p, 0x32);
        break;
    case 7: case 8:
        if (p[0xE2] & 1) *(u16 *)(p + 0x8A) &= ~1;
        else *(u16 *)(p + 0x8A) |= 1;
        func_800EB6D4(p, 0x18);
        *(s32 *)(p + 0x18) = 3;
        break;
    case 10:
        func_800EB6D4(p, 0x34);
        *(s32 *)(p + 0x18) = 1;
        break;
    default:
        if ((u8)(p[0xE2] - 0x14) < 0x1C) {
            if (p[0xE2] & 1) *(u16 *)(p + 0x8A) |= 1;
            else *(u16 *)(p + 0x8A) &= ~1;
            if ((u8)(p[0xE2] - 0x2C) < 2) *(u16 *)(p + 0x80) |= 0x10;
            else *(u16 *)(p + 0x80) &= ~0x10;
            *(s16 *)(p + 0xCA) = 0;
            p[0xE5] = 0;
            func_800EB6D4(p, 0x31);
        } else {
            func_800EB6D4(p, 1);
        }
        break;
    }
}
