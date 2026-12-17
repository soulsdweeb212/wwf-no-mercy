#include "common.h"

#ifdef TARGET_PC
/* PC: port_decls.h declares the four functions; D_800F6134 holds the address of the flash save image
 * (func_800E49FC_ovl1), an s32 on the N64. */
extern u8 *D_800F6134;
#else
s32 func_8000B4B8(s32, s32);
s32 func_8000B560(s32);
s32 func_800E28C8_ovl1(s32, s32);
s32 func_800E2A7C_ovl1(s32, s32);
extern s32 D_800F6134;
#endif

/* func_800E347C_ovl1 - name: unpackAllWrestlers()
 *
 * Unpacks every wrestler of rows 1 to 0x53 from the flash save image: his four costumes (func_800E28C8_ovl1 into
 * func_8000B4B8's records) and, from row 0x41 on, his 216-byte record (func_800E2A7C_ovl1).
 */
#ifdef TARGET_PC
/* PC: the places in the save image and the records that func_8000B4B8 (a costume's) and func_8000B560 (a
 * wrestler's) return are addresses, s32s on the N64. */
void func_800E347C_ovl1(void) {
    char *wrestler;
    s32 j;
    u8 *entry;
    s32 i;
    s32 offset;
    u8 *row;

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
        wrestler = func_8000B560(i);
        if (i >= 0x41) {
            func_800E2A7C_ovl1(D_800F6134 + offset, wrestler);
        }
        offset += 0xDC;
        i += 1;
        row += 0x114;
    } while (i < 0x54);
}
#else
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
#endif
