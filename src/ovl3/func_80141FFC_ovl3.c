#include "common.h"

typedef struct {
    s8 unk0[2];
    s8 unk2;
    s8 unk3;
    u8 unk4;
    u8 unk5[5];
} Row;

u8 *func_800E6DDC_ovl1(s32);
void bzero(void *, s32);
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
extern u8 D_80105A00[];
extern s8 D_801064E0[];
extern u8 D_8014E3DC[];

/* func_80141FFC_ovl3 - name: buildFigureParts()
 *
 * Fills overlay 1's figure parts (func_800E6DDC_ovl1(0), 0x3F bytes) from the 13 rows of the parts table: each
 * part's choice (D_80105A00) and its one or two colours (D_801064E0, by D_8014E3DC). Sets D_801064E0[0x1B] to 2.
 */
void func_80141FFC_ovl3(void) {
    u8 *parts = func_800E6DDC_ovl1(0);
    s8 colours[2]; // unused; the ROM's frame has these 8 bytes
    Row *row = D_8014F7B0;
    s32 i;

    bzero(parts, 0x3F);
    for (i = 0; i < 0xD; i++, row++) {
        parts[row->unk4 * 3] = D_80105A00[i];
        if (row->unk3 != 0) {
            parts[row->unk4 * 3 + 1] = D_8014E3DC[D_801064E0[row->unk2]];
            if (row->unk3 == 2) {
                parts[row->unk4 * 3 + 2] = D_8014E3DC[D_801064E0[row->unk2 + 1]];
            }
        }
    }
    D_801064E0[0x1B] = 2;
}
