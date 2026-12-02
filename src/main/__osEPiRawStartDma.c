#include "common.h"

/* Originally func_8002EBB0 (its address name in decompdecomp's split assembly); the name __osEPiRawStartDma comes from decompdecomp's symbol list. */

typedef struct {
    u32 next;
    u8 type;
    u8 latency;
    u8 pageSize;
    u8 relDuration;
    u8 pulse;
    u8 domain;
    u8 pad[2];
    u32 baseAddress;
} PiHandle;
extern PiHandle *__osCurrentHandle[];
u32 func_80034AE0(void *);

#define IO_READ(a) (*(vu32 *)(0xA0000000 | (a)))
#define IO_WRITE(a, d) (*(vu32 *)(0xA0000000 | (a)) = (u32)(d))

s32 __osEPiRawStartDma(PiHandle *pihandle, s32 direction, u32 devAddr, void *dramAddr, u32 size)
{
    u32 stat;
    u32 domain;

    stat = IO_READ(0x04600010);
    while (stat & 3) {
        stat = IO_READ(0x04600010);
    }
    domain = pihandle->domain;
    if (__osCurrentHandle[domain]->type != pihandle->type) {
        PiHandle *cHandle = __osCurrentHandle[domain];
        if (domain == 0) {
            if (cHandle->latency != pihandle->latency) IO_WRITE(0x04600014, pihandle->latency);
            if (cHandle->pageSize != pihandle->pageSize) IO_WRITE(0x0460001C, pihandle->pageSize);
            if (cHandle->relDuration != pihandle->relDuration) IO_WRITE(0x04600020, pihandle->relDuration);
            if (cHandle->pulse != pihandle->pulse) IO_WRITE(0x04600018, pihandle->pulse);
        } else {
            if (cHandle->latency != pihandle->latency) IO_WRITE(0x04600024, pihandle->latency);
            if (cHandle->pageSize != pihandle->pageSize) IO_WRITE(0x0460002C, pihandle->pageSize);
            if (cHandle->relDuration != pihandle->relDuration) IO_WRITE(0x04600030, pihandle->relDuration);
            if (cHandle->pulse != pihandle->pulse) IO_WRITE(0x04600028, pihandle->pulse);
        }
        cHandle->type = pihandle->type;
        cHandle->latency = pihandle->latency;
        cHandle->pageSize = pihandle->pageSize;
        cHandle->relDuration = pihandle->relDuration;
        cHandle->pulse = pihandle->pulse;
    }
    IO_WRITE(0x04600000, func_80034AE0(dramAddr));
    IO_WRITE(0x04600004, (pihandle->baseAddress | devAddr) & 0x1FFFFFFF);
    switch (direction) {
    case 0:
        IO_WRITE(0x0460000C, size - 1);
        break;
    case 1:
        IO_WRITE(0x04600008, size - 1);
        break;
    default:
        return -1;
    }
    return 0;
}
