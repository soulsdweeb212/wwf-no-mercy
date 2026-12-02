#include "common.h"

/* Originally func_8003EC40 (its address name in decompdecomp's split assembly); the name corrupted_init comes from decompdecomp's symbol list. */

typedef union {
    struct { u8 bank; u8 page; } inode_t;
    u16 ipage;
} InodeUnit;
typedef struct { InodeUnit inode_page[128]; } Inode;
typedef struct {
    char pad[0x60];
    s32 inode_start_page;
    u8 banks;
} Pfs;
s32 __osPfsRWInode(Pfs *, Inode *, s32, s32);
s32 corrupted_init(Pfs *pfs, u8 *cache)
{
    s32 i;
    s32 n;
    s32 offset;
    u32 cnt;
    u32 bank;
    u32 t;
    InodeUnit tpage;
    Inode tmp_inode;
    s32 ret;
    u8 *c;

    i = 255;
    c = cache + 0xFF;
    for (; i >= 0; i--, c--) {
        c[0x101] = 0;
    }
    cache[0x100] = 0xFF;
    cnt = 0;
    if (pfs->banks != 0) {
        do {
            bank = cnt & 0xFF;
            if (bank != 0) {
                offset = 1;
            } else {
                offset = pfs->inode_start_page;
            }
            ret = __osPfsRWInode(pfs, &tmp_inode, 0, bank);
            if (ret != 0 && ret != 3) {
                return ret;
            }
            i = offset;
            if (i < 128) {
                t = bank;
                for (; i < 128; i++) {
                    tpage = tmp_inode.inode_page[i];
                    if (tpage.ipage >= pfs->inode_start_page && tpage.inode_t.bank != t) {
                        n = ((tpage.inode_t.page & 0x7F) >> 2) + ((tpage.inode_t.bank & 7) << 5);
                        (n + cache)[0x101] |= 1 << (bank & 7);
                    }
                }
            }
            cnt++;
        } while ((cnt & 0xFF) < pfs->banks);
    }
    return 0;
}
