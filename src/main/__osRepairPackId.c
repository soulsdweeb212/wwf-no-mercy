#include "common.h"

/* Originally func_8003B528 (its address name in decompdecomp's split assembly); the name __osRepairPackId comes from decompdecomp's symbol list. */

typedef struct {
    u32 repaired;
    u32 random;
    u64 serial_mid;
    u64 serial_low;
    u16 deviceid;
    u8 banks;
    u8 version;
    u16 checksum;
    u16 inverted_checksum;
} __OSPackId;

typedef struct {
    s32 status;
    void *queue;
    s32 channel;
    u8 pad[0x65 - 0xC];
    u8 activebank;
} OSPfs;

s32 __osPfsSelectBank(OSPfs *, u8);
s32 __osContRamRead(void *, s32, u16, u8 *);
s32 __osContRamWrite(void *, s32, u16, u8 *, s32);
u32 osGetCount(void);

#define ERRCK(fn) ret = fn; if (ret != 0) return ret;

static inline void __osIdCheckSum(u16 *ptr, u16 *csum, u16 *icsum) {
    u16 data = 0;
    u32 j;

    *csum = *icsum = 0;
    for (j = 0; j < ((sizeof(__OSPackId) - 4) / sizeof(u8)); j += 2) {
        data = *((u16 *)((u32)ptr + j));
        *csum += data;
        *icsum += ~data;
    }
}

s32 __osRepairPackId(OSPfs *pfs, __OSPackId *badid, __OSPackId *newid) {
    s32 ret = 0;
    u8 temp[32];
    u8 comp[32];
    u8 mask = 0;
    int i;
    int j = 0;
    u16 index[4];

    newid->repaired = -1;
    newid->random = osGetCount();
    newid->serial_mid = badid->serial_mid;
    newid->serial_low = badid->serial_low;
    if (pfs->activebank != 0) {
        ERRCK(__osPfsSelectBank(pfs, 0));
    }
    do {
        ERRCK(__osPfsSelectBank(pfs, j));
        ERRCK(__osContRamRead(pfs->queue, pfs->channel, 0, temp));
        temp[0] = j | 0x80;
        for (i = 1; i < 32; i++) {
            temp[i] = ~temp[i];
        }
        ERRCK(__osContRamWrite(pfs->queue, pfs->channel, 0, temp, 0));
        ERRCK(__osContRamRead(pfs->queue, pfs->channel, 0, comp));
        for (i = 0; i < 32; i++) {
            if (comp[i] != temp[i]) {
                break;
            }
        }
        if (i != 32) {
            break;
        }
        if (j > 0) {
            ERRCK(__osPfsSelectBank(pfs, 0));
            ERRCK(__osContRamRead(pfs->queue, pfs->channel, 0, temp));
            if (temp[0] != 0x80) {
                break;
            }
        }
        j++;
    } while (j < 62);
    if (pfs->activebank != 0) {
        ERRCK(__osPfsSelectBank(pfs, 0));
    }
    if (j > 0) {
        mask = 1;
    } else {
        mask = 0;
    }
    newid->deviceid = (badid->deviceid & (u16)~1) | mask;
    newid->banks = j;
    newid->version = badid->version;
    __osIdCheckSum((u16 *)newid, &newid->checksum, &newid->inverted_checksum);
    index[0] = 1;
    index[1] = 3;
    index[2] = 4;
    index[3] = 6;
    for (i = 0; i < 4; i++) {
        ERRCK(__osContRamWrite(pfs->queue, pfs->channel, index[i], (u8 *)newid, 1));
    }
    ERRCK(__osContRamRead(pfs->queue, pfs->channel, 1, temp));
    for (i = 0; i < 32; i++) {
        if (temp[i] != ((u8 *)newid)[i]) {
            return 11;
        }
    }
    return 0;
}
