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
extern u8 D_8014FA0E[][6];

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
