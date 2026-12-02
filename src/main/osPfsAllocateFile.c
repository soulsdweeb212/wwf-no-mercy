#include "common.h"

/* Originally func_80039C20 (its address name in decompdecomp's split assembly); the name osPfsAllocateFile comes from decompdecomp's symbol list. */

typedef union OSInodeUnit {
    struct {
        u8 bank;
        u8 page;
    } inode_t;
    u16 ipage;
} OSInodeUnit;
typedef struct OSPfsDir {
    u32 game_code;
    u16 company_code;
    OSInodeUnit start_page;
    u8 status;
    u8 reserved;
    u16 data_sum;
    u8 ext_name[4];
    u8 game_name[16];
} OSPfsDir;
typedef struct OSPfsInode {
    OSInodeUnit inode_page[128];
} OSPfsInode;
typedef struct OSPfs {
    s32 status;
    s32 queue;
    s32 channel;
    char padC[0x50];
    s32 dir_table;
    char pad60[4];
    u8 banks;
} OSPfs;
void bcopy(void *, void *, s32);
s32 func_80039F2C(OSPfs *, OSPfsInode *, s32, s32 *, u8, s32 *, s32 *);
s32 func_8003A850(OSPfs *, u16, u32, u8 *, u8 *, s32 *);
s32 func_8003ACF0(OSPfs *, s32 *);
s32 __osPfsRWInode(OSPfs *, OSPfsInode *, u8, u8);
s32 __osContRamWrite(s32, s32, u16, void *, s32);

s32 osPfsAllocateFile(OSPfs *pfs, u16 company_code, u32 game_code, u8 *game_name, u8 *ext_name,
                  s32 file_size_in_bytes, s32 *file_no) {
    s32 start_page;
    s32 decleared;
    s32 last_page;
    s32 old_last_page = 0;
    s32 ret;
    s32 file_size_in_pages;
    OSPfsInode inode;
    OSPfsInode backup_inode;
    OSPfsDir dir;
    s32 bank;
    s32 old_bank = 0;
    OSInodeUnit first_page;
    s32 old_file = 0;
    s32 bytes;
    s32 page;

    if (company_code == 0 || game_code == 0) {
        return 5;
    }
    file_size_in_pages = (file_size_in_bytes + 0xFF) / 256;
    if ((ret = func_8003A850(pfs, company_code, game_code, game_name, ext_name, file_no)) != 0 && ret != 5) {
        return ret;
    }
    if (*file_no != -1) {
        return 9;
    }
    func_8003ACF0(pfs, &bytes);
    if (bytes < file_size_in_bytes) {
        return 7;
    }
    if (file_size_in_pages == 0) {
        return 5;
    }
    if ((ret = func_8003A850(pfs, 0, 0, NULL, NULL, file_no)) != 0 && ret != 5) {
        return ret;
    }
    if (*file_no == -1) {
        return 8;
    }
    for (bank = 0; (u8)bank < pfs->banks; bank++) {
        if ((ret = __osPfsRWInode(pfs, &inode, 0, bank)) != 0) {
            return ret;
        }
        if ((ret = func_80039F2C(pfs, &inode, file_size_in_pages, &start_page, bank, &decleared, &last_page)) != 0) {
            return ret;
        }
        if (start_page != -1) {
            if (old_file != 0) {
                backup_inode.inode_page[old_last_page].inode_t.bank = bank;
                backup_inode.inode_page[old_last_page].inode_t.page = start_page;
                if ((ret = __osPfsRWInode(pfs, &backup_inode, 1, old_bank)) != 0) {
                    return ret;
                }
            } else {
                do {
                    page = start_page & 0xFF;
                    first_page.ipage = (bank << 8) | page;
                } while (0);
            }
            if (decleared >= file_size_in_pages) {
                file_size_in_pages = 0;
                if ((ret = __osPfsRWInode(pfs, &inode, 1, bank)) != 0) {
                    return ret;
                }
                break;
            } else {
                bcopy(&inode, &backup_inode, 0x100);
                old_last_page = last_page;
                old_bank = bank;
                old_file++;
                file_size_in_pages -= decleared;
            }
        }
    }
    if (file_size_in_pages > 0 || start_page == -1) {
        return 3;
    }
    dir.company_code = company_code;
    dir.start_page = first_page;
    dir.data_sum = 0;
    dir.game_code = game_code;
    bcopy(game_name, dir.game_name, 0x10);
    bcopy(ext_name, dir.ext_name, 4);
    return __osContRamWrite(pfs->queue, pfs->channel, pfs->dir_table + *file_no, &dir, 0);
}
