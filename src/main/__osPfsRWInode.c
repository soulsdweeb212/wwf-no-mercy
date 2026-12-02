#include "common.h"

/* Originally func_8003BBFC (its address name in decompdecomp's split assembly); the name __osPfsRWInode comes from decompdecomp's symbol list. */

typedef union OSInodeUnit {
    struct {
        u8 bank;
        u8 page;
    } inode_t;
    u16 ipage;
} OSInodeUnit;
typedef struct OSPfsInode {
    OSInodeUnit inode_page[128];
} OSPfsInode;
typedef struct OSPfs {
    s32 status;
    s32 queue;
    s32 channel;
    char padC[0x48];
    s32 inode_table;
    s32 minode_table;
    s32 dir_table;
    s32 inode_start_page;
    u8 banks;
    u8 activebank;
} OSPfs;
extern s32 D_80054AD0;
extern u8 D_80054AD4;
extern OSPfsInode D_800A9478;
void bcopy(void *, void *, s32);
s32 __osPfsSelectBank(OSPfs *, s32);
s32 __osContRamRead(s32, s32, u16, u8 *);
s32 __osContRamWrite(s32, s32, u16, u8 *, s32);

static inline s32 pfs_sum(u8 *ptr, s32 len) {
    s32 i;
    s32 sum = 0;
    u8 *p = ptr;

    for (i = 0; i < len; i++) {
        sum += *p;
        p++;
    }
    return sum;
}

s32 __osPfsRWInode(OSPfs *pfs, OSPfsInode *inode, u8 flag, u8 bank) {
    s32 j;
    s32 ret;
    s32 offset;
    u8 *addr;

    if (flag == 0 && bank == D_80054AD4 && pfs->channel == D_80054AD0) {
        bcopy(&D_800A9478, inode, 0x100);
        return 0;
    }
    if (pfs->activebank != 0) {
        if ((ret = __osPfsSelectBank(pfs, 0)) != 0) {
            return ret;
        }
    }
    offset = 1;
    if (bank == 0) {
        offset = pfs->inode_start_page;
    }
    if (flag == 1) {
        inode->inode_page[0].inode_t.page = pfs_sum((u8 *)inode + offset * 2, (0x80 - offset) * 2);
    }
    for (j = 0; j < 8; j++) {
        addr = (u8 *)inode + j * 32;
        if (flag == 1) {
            __osContRamWrite(pfs->queue, pfs->channel, pfs->inode_table + bank * 8 + j, addr, 0);
            ret = __osContRamWrite(pfs->queue, pfs->channel, pfs->minode_table + bank * 8 + j, addr, 0);
        } else {
            ret = __osContRamRead(pfs->queue, pfs->channel, pfs->inode_table + bank * 8 + j, addr);
        }
        if (ret != 0) {
            return ret;
        }
    }
    if (flag == 0) {
        if ((u8)pfs_sum((u8 *)inode + offset * 2, (0x80 - offset) * 2) != inode->inode_page[0].inode_t.page) {
            for (j = 0; j < 8; j++) {
                addr = (u8 *)inode + j * 32;
                __osContRamRead(pfs->queue, pfs->channel, pfs->minode_table + bank * 8 + j, addr);
            }
            if ((u8)pfs_sum((u8 *)inode + offset * 2, (0x80 - offset) * 2) != inode->inode_page[0].inode_t.page) {
                return 3;
            }
            for (j = 0; j < 8; j++) {
                addr = (u8 *)inode + j * 32;
                __osContRamWrite(pfs->queue, pfs->channel, pfs->inode_table + bank * 8 + j, addr, 0);
            }
        }
    }
    D_80054AD4 = bank;
    bcopy(inode, &D_800A9478, 0x100);
    D_80054AD0 = pfs->channel;
    return 0;
}
