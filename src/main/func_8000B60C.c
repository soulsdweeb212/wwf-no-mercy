#include "common.h"

#ifndef TARGET_PC /* on PC, declared below, with the types of its definition */
s32 func_8001A9A0();
#endif
s32 bzero();

#ifdef TARGET_PC
/* PC: the first parameter is an address, an s32 on the N64. */
void func_8001A9A0(s8 *, u8 *);

void func_8000B60C(void *record, u8 *a) {
    u8 *arg0 = record;
#else
void func_8000B60C(s32 arg0, u8 *a) {
#endif
    u8 b[0x3F];
    bzero(b, 0x3F);
    b[0] = a[0];
    b[1] = a[1];
    b[3] = a[2];
    b[4] = a[3];
    b[5] = a[4];
    b[6] = a[5];
    b[7] = a[6];
    b[8] = a[7];
    b[9] = a[8];
    b[0xA] = a[9];
    b[0xB] = a[0xA];
    b[0xC] = a[0x1C];
    b[0xF] = a[0x1D];
    b[0x12] = a[0x1E];
    b[0x13] = a[0x1F];
    b[0x15] = a[0x20];
    b[0x18] = a[0x21];
    b[0x1B] = a[0x22];
    b[0x1E] = a[0xC];
    b[0x1F] = a[0xD];
    b[0x21] = a[0x11];
    b[0x22] = a[0x12];
    b[0x24] = a[0x13];
    b[0x25] = a[0x14];
    b[0x27] = a[0xF];
    b[0x28] = a[0x10];
    b[0x2A] = a[0x15];
    b[0x2B] = a[0x16];
    b[0x2D] = a[0x17];
    b[0x2E] = a[0x18];
    b[0x30] = a[0x19];
    b[0x31] = a[0x1A];
    b[0x32] = a[0x1B];
    b[0x33] = a[0xE];
    b[0x36] = a[0x23];
    b[0x37] = a[0x24];
    b[0x39] = a[0xB];
    b[0x3C] = a[0x25];
#ifdef TARGET_PC
    func_8001A9A0((s8 *)b, arg0 + 0x31);
#else
    func_8001A9A0(b, arg0 + 0x31);
#endif
}
