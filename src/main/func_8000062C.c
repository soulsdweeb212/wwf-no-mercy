#include "common.h"

typedef struct { void *a; s32 b; s32 c; s32 d; } Req;
extern s32 D_800570F8;
extern Req D_800570FC;
extern s32 D_80057184;
s32 func_8002EDA0(s32, void *, s32);
s32 osCartRomInit();
#ifndef TARGET_PC /* on PC, port_decls.h declares osInvalDCache */
void osInvalDCache(s32, s32);
#endif
void func_80036B60(void *, void *, s32);
void func_80036CD0(void *, void *, s32);

/* Reads arg2 bytes of the cartridge ROM, from the ROM address arg0, into RAM at arg1: the game's one ROM reader (the
 * resource loader func_80003C94 uses it). It invalidates the data cache over the destination, then moves the bytes by
 * PI DMA in pieces of at most D_80057184 bytes, each request sent through func_8002EDA0 (retried until it is taken)
 * and waited for on the message queue sp10. A size of 0 or less reads nothing. */
#ifdef TARGET_PC
/* PC: the port keeps the checked ROM in memory, and port_rom_read copies from it (port.h). The N64 code moves the bytes
 * by PI DMA, D_80057184 bytes at a time, and waits for each piece on a message queue; on PC one copy does it all. As
 * on N64, a size of 0 or less reads nothing. src is a ROM address, an offset into the ROM. */
void func_8000062C(RomAddr src, void *dst, s32 size) {
    if (size > 0) {
        port_rom_read(dst, src, (u32)size);
    }
}
#else
void func_8000062C(s32 arg0, s32 arg1, s32 arg2) {
    u8 sp10[24];
    s32 sp28;
    s32 sp2C;
    s32 n;
    s32 s3, s4;

    func_80036B60(sp10, &sp28, 1);
    osInvalDCache(arg1, arg2);
    s4 = arg0 + ((u8)arg0 >> 8);
    s3 = arg1;
    while (arg2 > 0) {
        n = arg2;
        if (D_80057184 < arg2) n = D_80057184;
        D_800570FC.a = sp10;
        *((u8 *)&D_800570FC - 2) = 0;
        D_800570FC.c = s4;
        D_800570FC.b = s3;
        D_800570FC.d = n;
        while (func_8002EDA0(osCartRomInit(), &D_800570F8, 0) != 0) {}
        func_80036CD0(sp10, &sp2C, 1);
        s4 += n;
        arg2 -= n;
        s3 += n;
    }
}
#endif
