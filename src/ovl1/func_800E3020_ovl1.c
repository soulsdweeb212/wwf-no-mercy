#include "common.h"

typedef struct {
    u16 unk0;
    u16 unk2;
} Pair;

typedef struct {
    Pair unk0[9];
    u8 pad24[2];
    u8 unk26[0x12];
} Src;

typedef struct {
    u8 unk0[0xE];
    u8 unkE[9];
} Dst;

void bzero(void *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800083BC */
void func_800083BC(void *, void *, s32);
#endif
extern Src D_800A9990[];
extern u8 *D_800F6134;

/* func_800E3020_ovl1 - name: packTeams()
 *
 * Packs the 12 records of D_800A9990 (0x38 bytes each) into +0x6C48 of the save image, 0x17 bytes each: the 16-char
 * text at +0x26 as 7-bit characters (func_800083BC), then the low byte of each of the 9 member numbers (+0x02 of each
 * pair) (inferred: teams of wrestlers).
 */
void func_800E3020_ovl1(void) {
    Dst *dst = (Dst *) (D_800F6134 + 0x6C48);
    Src *src = D_800A9990;
    s32 i;
    s32 j;

    bzero(dst, 0x114);
    for (i = 0; i < 12;) {
        func_800083BC(dst, src->unk26, 0x10);
        for (j = 0; j < 9; j++) {
            dst->unkE[j] = src->unk0[j].unk2;
        }
        i++;
        dst++;
        src++;
    }
}
