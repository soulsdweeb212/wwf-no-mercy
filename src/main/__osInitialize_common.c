#include "common.h"

/* Originally func_8003C478 (its address name in decompdecomp's split assembly); the name __osInitialize_common comes from decompdecomp's symbol list. */

typedef struct {
    u32 inst1;
    u32 inst2;
    u32 inst3;
    u32 inst4;
} __osExceptionVector;

u32 func_8003E280(void);
void func_8003E2B0(u32);
void __osSetFpcCsr(u32);
void func_8003E2C0(u32);
s32 func_8003E3D0(u32, u32 *);
s32 func_8003E420(u32, u32);
void func_80034440(void *, s32);
void func_800343C0(void *, s32);
void func_8003E5B0(void);
void func_8003E550(void);
u32 func_8003E260(void);
void bzero(void *, s32);
void func_8003C760(void);

extern s32 D_800A9980;
extern s32 D_80000300;
extern s32 D_8000030C;
extern u8 D_8000031C[];
extern u64 D_80054AF0;
extern u32 D_80054AF8;
extern u8 D_800A5FB4;
extern u8 D_800A5FB5;
extern u8 D_800A5FB6;
extern u8 D_800A5FB7;
extern u8 D_800A5FB8;
extern u8 D_8009ED2C;
extern u8 D_8009ED2D;
extern u8 D_8009ED2E;
extern u8 D_8009ED2F;
extern u8 D_8009ED30;

#define IO_READ(addr) (*(vu32 *)(addr))
#define IO_WRITE(addr, data) (*(vu32 *)(addr) = (u32)(data))

void __osInitialize_common(void) {
    u32 pifdata;

    D_800A9980 = 1;
    func_8003E2B0(func_8003E280() | 0x20000000);
    __osSetFpcCsr(0x01000800);
    func_8003E2C0(0x04900000);
    while (func_8003E3D0(0x1FC007FC, &pifdata)) {
    }
    while (func_8003E420(0x1FC007FC, pifdata | 8)) {
    }
    *(__osExceptionVector *)0x80000000 = *(__osExceptionVector *)func_8003C760;
    *(__osExceptionVector *)0x80000080 = *(__osExceptionVector *)func_8003C760;
    *(__osExceptionVector *)0x80000100 = *(__osExceptionVector *)func_8003C760;
    *(__osExceptionVector *)0x80000180 = *(__osExceptionVector *)func_8003C760;
    func_80034440((void *)0x80000000, 0x190);
    func_800343C0((void *)0x80000000, 0x190);
    D_800A5FB4 = 7;
    D_8009ED2C = 7;
    D_800A5FB5 = IO_READ(0xA4600014);
    D_800A5FB8 = IO_READ(0xA4600018);
    D_800A5FB6 = IO_READ(0xA460001C);
    D_800A5FB7 = IO_READ(0xA4600020);
    D_8009ED2D = IO_READ(0xA4600024);
    D_8009ED30 = IO_READ(0xA4600028);
    D_8009ED2E = IO_READ(0xA460002C);
    D_8009ED2F = IO_READ(0xA4600030);
    func_8003E5B0();
    func_8003E550();
    D_80054AF0 = D_80054AF0 * 3 / 4;
    if (D_8000030C == 0) {
        bzero(D_8000031C, 0x40);
    }
    if (D_80000300 == 0) {
        D_80054AF8 = 0x02F5B2D2;
    } else if (D_80000300 == 2) {
        D_80054AF8 = 0x02E6025C;
    } else {
        D_80054AF8 = 0x02E6D354;
    }
    if (func_8003E260() & 0x1000) {
        while (1) {
        }
    }
    IO_WRITE(0xA4500008, 1);
    IO_WRITE(0xA4500010, 0x3FFF);
    IO_WRITE(0xA4500014, 0xF);
}
