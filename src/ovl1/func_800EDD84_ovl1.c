#include "common.h"

typedef struct {
    u8 unk0;
    u8 pad1[0x13];
    u8 unk14;
    u8 pad15[7];
} Unk800A3DC2;

extern s32 D_800457AC;
extern s32 D_800A10EC;
extern Unk800A3DC2 D_800A3DC2[];

/* func_800EDD84_ovl1 - name: checkWrestlersLeft(condition)
 *
 * Counts D_800457AC less the bytes +2 and +0x16 of each of the four 0x1C-byte rows at D_800A3DC0, plus one when bit
 * 0 of D_800A10EC is clear, and returns -1 when condition holds: 0x10 when that bit is set; 0x20, 0x30, 0x40 when
 * fewer than 13, 16 or 25 are left; else 1.
 *
 * Worth knowing:
 *   - The C names the rows from +2 (D_800A3DC2); that the two bytes count eliminations is inferred.
 */
s32 func_800EDD84_ovl1(u32 arg0) {
    s32 ret = 1;
    s32 n = D_800457AC;
    s32 flag;
    s32 i;

    for (i = 0; i < 4; i++) {
        n -= D_800A3DC2[i].unk14;
        n -= D_800A3DC2[i].unk0;
    }
    flag = D_800A10EC & 1;
    n += flag == 0;
    switch (arg0) {
        case 0x10:
            if (flag != 0) {
                ret = -1;
            }
            break;
        case 0x20:
            if (n < 0xD) {
                ret = -1;
            }
            break;
        case 0x30:
            if (n < 0x10) {
                ret = -1;
            }
            break;
        case 0x40:
            if (n < 0x19) {
                ret = -1;
            }
            break;
    }
    return ret;
}
