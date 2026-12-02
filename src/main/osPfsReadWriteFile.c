#include "common.h"

/* Originally func_8003A270 (its address name in decompdecomp's split assembly); the name osPfsReadWriteFile comes from decompdecomp's symbol list. */

typedef union {
    struct {
        u8 bank;
        u8 page;
    } inode_t;
    u16 ipage;
} __OSInodeUnit;

typedef struct {
    __OSInodeUnit inode_page[128];
} __OSInode;

typedef struct {
    u32 game_code;
    u16 company_code;
    __OSInodeUnit start_page;
    u8 status;
    s8 reserved;
    u16 data_sum;
    u8 ext_name[4];
    u8 game_name[16];
} __OSDir;

typedef struct {
    s32 status;
    void *queue;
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
} OSPfs;

s32 __osPfsRWInode(OSPfs *pfs, __OSInode *inode, u8 flag, u8 bank);
s32 __osPfsGetStatus(void *queue, s32 channel);
s32 __osPfsSelectBank(OSPfs *pfs, u8 bank);
s32 __osCheckId(OSPfs *pfs);
s32 __osContRamRead(void *queue, s32 channel, u16 addr, u8 *buffer);
s32 __osContRamWrite(void *queue, s32 channel, u16 addr, u8 *buffer, s32 force);

#define CHECK_IPAGE(p, pfs) (((p).ipage >= (pfs)->inode_start_page) && ((p).inode_t.bank < (pfs)->banks) && ((p).inode_t.page >= 1) && ((p).inode_t.page < 128))

static inline s32 __osPfsGetNextPage(OSPfs *pfs, u8 *bank, __OSInode *inode, __OSInodeUnit *page) {
    s32 ret;

    if (page->inode_t.bank != *bank) {
        *bank = page->inode_t.bank;
        ret = __osPfsRWInode(pfs, inode, 0, *bank);
        if (ret != 0) {
            return ret;
        }
    }
    *page = inode->inode_page[page->inode_t.page];
    if (!CHECK_IPAGE(*page, pfs)) {
        if (page->ipage == 1) {
            return 5;
        }
        return 3;
    }
    return 0;
}

s32 osPfsReadWriteFile(OSPfs *pfs, s32 file_no, u8 flag, s32 offset, s32 size_in_bytes, u8 *data_buffer) {
    s32 blocks;
    s32 sector;
    s32 addr;
    u8 *buffer;
    __OSDir dir;
    __OSInode inode;
    u8 bank;
    __OSInodeUnit cur_page;
    s32 ret;

    if (file_no >= pfs->dir_size || file_no < 0) {
        return 5;
    }
    if (size_in_bytes <= 0 || (size_in_bytes & 0x1F) != 0) {
        return 5;
    }
    if (offset < 0 || (offset & 0x1F) != 0) {
        return 5;
    }
    if ((pfs->status & 1) == 0) {
        return 5;
    }
    if (__osCheckId(pfs) == 2) {
        return 2;
    }
    if (pfs->activebank != 0) {
        ret = __osPfsSelectBank(pfs, 0);
        if (ret != 0) {
            return ret;
        }
    }
    ret = __osContRamRead(pfs->queue, pfs->channel, pfs->dir_table + file_no, (u8 *)&dir);
    if (ret != 0) {
        return ret;
    }
    if (dir.company_code == 0 || dir.game_code == 0) {
        return 5;
    }
    if (!CHECK_IPAGE(dir.start_page, pfs)) {
        if (dir.start_page.ipage == 1) {
            return 5;
        }
        return 3;
    }
    if (flag == 0 && (dir.status & 2) == 0) {
        return 6;
    }
    bank = 0xFF;
    sector = offset / 32;
    cur_page = dir.start_page;
    while (sector >= 8) {
        ret = __osPfsGetNextPage(pfs, &bank, &inode, &cur_page);
        if (ret != 0) {
            return ret;
        }
        sector -= 8;
    }
    blocks = size_in_bytes / 32;
    buffer = data_buffer;
    while (blocks > 0) {
        if (sector == 8) {
            ret = __osPfsGetNextPage(pfs, &bank, &inode, &cur_page);
            if (ret != 0) {
                return ret;
            }
            sector = 0;
        }
        if (pfs->activebank != cur_page.inode_t.bank) {
            ret = __osPfsSelectBank(pfs, cur_page.inode_t.bank);
            if (ret != 0) {
                return ret;
            }
        }
        addr = cur_page.inode_t.page * 8 + sector;
        if (flag == 0) {
            ret = __osContRamRead(pfs->queue, pfs->channel, addr, buffer);
        } else {
            ret = __osContRamWrite(pfs->queue, pfs->channel, addr, buffer, 0);
        }
        if (ret != 0) {
            return ret;
        }
        buffer += 32;
        blocks--;
        sector++;
    }
    if (flag == 1 && (dir.status & 2) == 0) {
        dir.status |= 2;
        if (pfs->activebank != 0) {
            ret = __osPfsSelectBank(pfs, 0);
            if (ret != 0) {
                return ret;
            }
        }
        ret = __osContRamWrite(pfs->queue, pfs->channel, pfs->dir_table + file_no, (u8 *)&dir, 0);
        if (ret != 0) {
            return ret;
        }
    }
    return __osPfsGetStatus(pfs->queue, pfs->channel);
}
