#include "common.h"

typedef struct {
    s8 unk0[2];
    s8 unk2;
    s8 unk3;
    u8 unk4;
    u8 unk5;
    u8 unk6[4];
} Row;

u8 *func_800E6DDC_ovl1(s32);
u8 *func_80141A78_ovl3(s32, u8 *);
#ifdef TARGET_PC
/* PC: D_8014F7B0 is no variable of its own: it is the table D_8014F7AC (20 rows of 10 bytes in overlay 3's data) seen
 * from its 5th byte, so this file's row i, fields unk2 to unk5, is bytes 6 to 9 of the table's row i. Overlay 4 uses
 * 0x8014F7B0 for a variable of its own, so on the PC this file reaches the table through D_8014F7AC (pc_rules 3.8 and
 * 3.9). Row's fields are all single bytes, so the table's bytes can be read as Rows from any place. */
extern u8 D_8014F7AC[20 * 10];
#define D_8014F7B0 ((Row *)&D_8014F7AC[4])
#else
extern Row D_8014F7B0[];
#endif
extern u8 D_8014E3DC[];

/* func_80141D50_ovl3 - name: setPartColours(part, which, colours)
 *
 * Writes the colours of part (a row of the parts table D_8014F7AC) into overlay 1's figure parts
 * (func_800E6DDC_ovl1(0)): for each of the row's colour places whose bit is set in which, the colour
 * D_8014E3DC[colours[j++]]; parts 0x41 and 0x81 use part 0 and 0xD, 0xFF none, and places from 2 on part 0x11.
 *
 * Worth knowing:
 *   - D_8014F7B0 is the parts table seen from its 5th byte (a name inside D_8014F7AC); overlay 4 uses that address
 *     for a variable of its own (inferred: the two overlays are never loaded together).
 */
void func_80141D50_ovl3(s32 arg0, s32 arg1, u8 *arg2) {
    u8 *p;
    s32 j = 0;
    s32 i;
    s32 n;
    Row *row;

    switch (D_8014F7B0[arg0].unk5) {
        case 0xFF:
            return;
        case 0x41:
            p = func_80141A78_ovl3(0, func_800E6DDC_ovl1(0));
            break;
        case 0x81:
            p = func_80141A78_ovl3(0xD, func_800E6DDC_ovl1(0));
            break;
        default:
            p = func_80141A78_ovl3(arg0, func_800E6DDC_ovl1(0));
            break;
    }
    row = D_8014F7B0;
    row += arg0;
    n = row->unk3;
    for (i = 0; i < n; i++) {
        if (i == 2) {
            p = func_80141A78_ovl3(0x11, func_800E6DDC_ovl1(0));
        }
        if ((arg1 >> i) & 1) {
            (p + (i & 1))[1] = D_8014E3DC[arg2[j++]];
        }
    }
}
