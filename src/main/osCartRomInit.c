#include "common.h"

/* Originally func_8002EE40 (its address name in decompdecomp's split assembly); the name osCartRomInit comes from decompdecomp's symbol list. */

typedef struct PiHandle {
    struct PiHandle *next;
    u8 type;
    u8 latency;
    u8 pageSize;
    u8 relDuration;
    u8 pulse;
    u8 domain;
    u32 baseAddress;
    u32 speed;
    u8 transferInfo[0x60];
} PiHandle;
extern s32 __osDisableInt(void);
extern void __osRestoreInt(s32);
extern void __osPiGetAccess(void);
extern void __osPiRelAccess(void);
extern void bzero(void *, s32);
extern PiHandle *__osPiTable;
extern s32 D_80053450;
extern PiHandle CartRomHandle;

PiHandle *osCartRomInit(void)
{
    u32 value;
    u32 saveMask;
    u32 latency, pulse, pageSize, relDuration;

    __osPiGetAccess();
    if (D_80053450 == 0) {
        __osPiRelAccess();
        return &CartRomHandle;
    }
    D_80053450 = 0;
    CartRomHandle.type = 0;
    CartRomHandle.baseAddress = 0xB0000000;
    CartRomHandle.domain = 0;
    CartRomHandle.speed = 0;
    bzero(CartRomHandle.transferInfo, 0x60);
    while (*(vu32 *)0xA4600010 & 3) {
    }
    latency = *(vu32 *)0xA4600014;
    pageSize = *(vu32 *)0xA460001C;
    relDuration = *(vu32 *)0xA4600020;
    pulse = *(vu32 *)0xA4600018;
    *(vu32 *)0xA4600014 = 0xFF;
    *(vu32 *)0xA460001C = 0;
    *(vu32 *)0xA4600020 = 3;
    *(vu32 *)0xA4600018 = 0xFF;
    value = *(vu32 *)(CartRomHandle.baseAddress | 0xA0000000);
    *(vu32 *)0xA4600014 = latency;
    *(vu32 *)0xA460001C = pageSize;
    *(vu32 *)0xA4600020 = relDuration;
    *(vu32 *)0xA4600018 = pulse;
    CartRomHandle.pageSize = (value >> 16) & 0xF;
    CartRomHandle.latency = value;
    CartRomHandle.relDuration = (value >> 20) & 0xF;
    CartRomHandle.pulse = value >> 8;
    saveMask = __osDisableInt();
    CartRomHandle.next = __osPiTable;
    __osPiTable = &CartRomHandle;
    __osRestoreInt(saveMask);
    __osPiRelAccess();
    return &CartRomHandle;
}
