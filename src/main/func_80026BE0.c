#include "common.h"

/* libultra's osDriveRomInit (io/driverominit.c): the handle of the 64DD's IPL ROM.
 * This object of the SDK was built with IDO, not with KMC GCC: see compiler_ranges in build.json. */

#define PI_STATUS_REG       (*(vu32 *)0xA4600010)
#define PI_BSD_DOM1_LAT_REG (*(vu32 *)0xA4600014)
#define PI_BSD_DOM1_PWD_REG (*(vu32 *)0xA4600018)
#define PI_BSD_DOM1_PGS_REG (*(vu32 *)0xA460001C)
#define PI_BSD_DOM1_RLS_REG (*(vu32 *)0xA4600020)
#define IO_READ(addr)       (*(vu32 *)((addr) | 0xA0000000))

typedef struct OSPiHandle {
    struct OSPiHandle *next;
    u8 type;
    u8 latency;
    u8 pageSize;
    u8 relDuration;
    u8 pulse;
    u8 domain;
    u32 baseAddress;
    u32 speed;
    u8 transferInfo[0x60];
} OSPiHandle;

extern s32 __osDisableInt(void);
extern void __osRestoreInt(s32);
extern void __osPiGetAccess(void);
extern void __osPiRelAccess(void);
extern void bzero(void *, s32);
extern OSPiHandle *__osPiTable;
extern OSPiHandle D_8008D1F0; /* __DriveRomHandle */

OSPiHandle *func_80026BE0(void)
{
    static s32 first = 1;
    u32 value;
    u32 saveMask;
    u32 latency, pageSize, relDuration, pulse;

    __osPiGetAccess();
    if (!first) {
        __osPiRelAccess();
        return &D_8008D1F0;
    }
    first = 0;
    D_8008D1F0.type = 1;
    D_8008D1F0.baseAddress = 0xA6000000;
    D_8008D1F0.domain = 0;
    D_8008D1F0.speed = 0;
    bzero(D_8008D1F0.transferInfo, 0x60);

    value = PI_STATUS_REG;
    while (value & 3) {
        value = PI_STATUS_REG;
    }
    latency = PI_BSD_DOM1_LAT_REG;
    pageSize = PI_BSD_DOM1_PGS_REG;
    relDuration = PI_BSD_DOM1_RLS_REG;
    pulse = PI_BSD_DOM1_PWD_REG;
    PI_BSD_DOM1_LAT_REG = 0xFF;
    PI_BSD_DOM1_PGS_REG = 0;
    PI_BSD_DOM1_RLS_REG = 3;
    PI_BSD_DOM1_PWD_REG = 0xFF;

    value = IO_READ(D_8008D1F0.baseAddress);
    D_8008D1F0.latency = value & 0xFF;
    D_8008D1F0.pageSize = (value >> 16) & 0xF;
    D_8008D1F0.relDuration = (value >> 20) & 0xF;
    D_8008D1F0.pulse = (value >> 8) & 0xFF;

    PI_BSD_DOM1_LAT_REG = latency;
    PI_BSD_DOM1_PGS_REG = pageSize;
    PI_BSD_DOM1_RLS_REG = relDuration;
    PI_BSD_DOM1_PWD_REG = pulse;

    saveMask = __osDisableInt();
    D_8008D1F0.next = __osPiTable;
    __osPiTable = &D_8008D1F0;
    __osRestoreInt(saveMask);
    __osPiRelAccess();
    return &D_8008D1F0;
}
