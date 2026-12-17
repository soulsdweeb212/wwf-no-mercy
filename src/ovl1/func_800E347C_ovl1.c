#include "common.h"

s32 func_8000B4B8(s32, s32);
s32 func_8000B560(s32);
s32 func_800E28C8_ovl1(s32, s32);
s32 func_800E2A7C_ovl1(s32, s32);
extern s32 D_800F6134;

/* func_800E347C_ovl1 - name: unpackAllWrestlers()
 *
 * Unpacks every wrestler of rows 1 to 0x53 from the flash save image: his four costumes (func_800E28C8_ovl1 into
 * func_8000B4B8's records) and, from row 0x41 on, his 216-byte record (func_800E2A7C_ovl1).
 */
void func_800E347C_ovl1(void) {
    s32 val;
    s32 j;
    s32 entry;
    s32 i;
    s32 offset;
    s32 row;

    row = D_800F6134;
    i = 1;
    offset = 0x23F0;
    do {
        j = 0;
        entry = row;
        do {
            func_800E28C8_ovl1(entry, func_8000B4B8(i, j));
            j += 1;
            entry += 0x44;
        } while (j < 4);
        val = func_8000B560(i);
        if (i >= 0x41) {
            func_800E2A7C_ovl1(D_800F6134 + offset, val);
        }
        offset += 0xDC;
        i += 1;
        row += 0x114;
    } while (i < 0x54);
}
