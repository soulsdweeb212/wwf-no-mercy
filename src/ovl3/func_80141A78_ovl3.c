#include "common.h"

typedef struct {
    u8 unk0;
    u8 unk1[9];
} Row;

#ifdef TARGET_PC
/* PC: D_8014F7B4 is no variable of its own: it is the table D_8014F7AC (20 rows of 10 bytes in overlay 3's data) seen
 * from its 9th byte, so this file's row i, field unk0, is byte 8 of the table's row i (pc_rules 3.8). Row's fields are
 * all single bytes, so the table's bytes can be read as Rows from any place. */
extern u8 D_8014F7AC[20 * 10];
#define D_8014F7B4 ((Row *)&D_8014F7AC[8])
#else
extern Row D_8014F7B4[];
#endif

s8 *func_80141A78_ovl3(s32 arg0, s8 *arg1) {
    return arg1 + D_8014F7B4[arg0].unk0 * 3;
}
