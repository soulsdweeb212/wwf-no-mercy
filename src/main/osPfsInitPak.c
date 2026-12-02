#include "common.h"

/* Originally func_8003AF00 (its address name in decompdecomp's split assembly); the name osPfsInitPak comes from decompdecomp's symbol list. */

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
} PackId;
typedef struct {
    s32 status;
    s32 queue;
    s32 channel;
    u8 id[32];
    u8 label[32];
    s32 version;
    s32 dir_size;
    s32 inode_table;
    s32 minode_table;
    s32 dir_table;
    s32 inode_start_page;
    u8 banks;
    u8 activebank;
} Pfs;
void bcopy(void *, void *, s32);
void func_80037394(void);
void func_80037400(void);
s32 func_8003B0F8(Pfs *);
s32 __osPfsGetStatus(s32, s32);
s32 __osPfsSelectBank(Pfs *, s32);
void func_8003B4E4(u16 *, u16 *, u16 *);
s32 __osRepairPackId(Pfs *, PackId *, PackId *);
s32 func_8003B814(Pfs *, PackId *);
s32 __osContRamRead(s32, s32, s32, void *);
s32 osPfsChecker(Pfs *);

s32 osPfsInitPak(s32 queue, Pfs *pfs, s32 channel)
{
    s32 ret;
    u16 sum;
    u16 isum;
    u8 temp[32];
    PackId *id;
    PackId newid;

    func_80037394();
    ret = __osPfsGetStatus(queue, channel);
    func_80037400();
    if (ret != 0) return ret;
    pfs->queue = queue;
    pfs->channel = channel;
    pfs->status = 0;
    if ((ret = func_8003B0F8(pfs)) != 0) return ret;
    if ((ret = __osPfsSelectBank(pfs, 0)) != 0) return ret;
    if ((ret = __osContRamRead(pfs->queue, pfs->channel, 1, temp)) != 0) return ret;
    func_8003B4E4((u16 *)temp, &sum, &isum);
    id = (PackId *)temp;
    if (id->checksum != sum || id->inverted_checksum != isum) {
        ret = func_8003B814(pfs, id);
        if (ret != 0) {
            pfs->status |= 4;
            return ret;
        }
    }
    if ((id->deviceid & 1) == 0) {
        ret = __osRepairPackId(pfs, id, &newid);
        if (ret != 0) {
            if (ret == 10) pfs->status |= 4;
            return ret;
        }
        id = &newid;
        if ((id->deviceid & 1) == 0) return 11;
    }
    bcopy(id, pfs->id, 32);
    pfs->version = id->version;
    pfs->banks = id->banks;
    pfs->inode_start_page = 1 + 2 + (2 * pfs->banks);
    pfs->dir_size = 2 * 8;
    pfs->inode_table = 1 * 8;
    pfs->minode_table = (1 + pfs->banks) * 8;
    pfs->dir_table = pfs->minode_table + (pfs->banks * 8);
    if ((ret = __osContRamRead(pfs->queue, pfs->channel, 7, pfs->label)) != 0) return ret;
    ret = osPfsChecker(pfs);
    pfs->status |= 1;
    return ret;
}
