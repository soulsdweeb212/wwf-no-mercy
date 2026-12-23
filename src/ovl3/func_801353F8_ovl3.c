#include "common.h"

typedef struct {
    u8 pad0[0x104];
    s32 unk104;
} S800A9478;

typedef struct {
    u8 pad0[0x70];
    s32 unk70[4];
} S800A5FB8;

void func_80135180_ovl3(s32);
extern S800A9478 D_800A9478;
extern S800A5FB8 D_800A5FB8;
#ifdef TARGET_PC
/* PC: D_8014FA0E is the byte +2 of each 6-byte row of the table D_8014FA0C, the one variable there (pc_rules 3.8): its
 * rows start 2 bytes before D_8014FA0E's (the ROM's rows are a count, a text id and four slots, from 0x8014FA0C). */
extern u8 D_8014FA0C[][6];
#define D_8014FA0E ((u8 (*)[6])&D_8014FA0C[0][2])
#else
extern u8 D_8014FA0E[][6];
#endif

void func_801353F8_ovl3(s32 arg0) {
    s32 i;
    u8 *src;

    if (D_800A9478.unk104 & 0x80) {
        if (D_800A9478.unk104 & 1) {
            D_800A5FB8.unk70[0] = D_8014FA0E[arg0 & 0xFF][1];
            D_800A5FB8.unk70[1] = D_8014FA0E[arg0 & 0xFF][2];
            D_800A5FB8.unk70[2] = D_8014FA0E[arg0 & 0xFF][0];
            D_800A5FB8.unk70[3] = D_8014FA0E[arg0 & 0xFF][3];
        } else {
            D_800A5FB8.unk70[0] = D_8014FA0E[arg0 & 0xFF][1];
            D_800A5FB8.unk70[1] = D_8014FA0E[arg0 & 0xFF][2];
            D_800A5FB8.unk70[2] = D_8014FA0E[arg0 & 0xFF][3];
            D_800A5FB8.unk70[3] = D_8014FA0E[arg0 & 0xFF][0];
        }
    } else {
        src = D_8014FA0E[arg0 & 0xFF];
        for (i = 0; i < 4; i++) {
            D_800A5FB8.unk70[i] = src[i];
        }
    }
    func_80135180_ovl3(0);
}
