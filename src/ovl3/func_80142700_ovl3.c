#include "common.h"

typedef struct {
    u8 unk0[6];
    s8 unk6;
    s8 unk7;
    u8 unk8[2];
} Row;

typedef struct {
    u8 pad0[0x61];
    u8 unk61;
    u16 unk62;
    u8 pad64[0x10];
    u8 unk74[0x14];
} Part;

extern Row D_8014F7AC[];
extern u8 D_801064E0[];

void func_80142700_ovl3(Part *arg0) {
    s32 i;
    s32 j;
    u8 *p = arg0->unk74;
    s32 bits = arg0->unk62 & 0x3F;
    Row *row = &D_8014F7AC[arg0->unk61];

    if (row->unk7 != 0) {
        for (i = 0, j = 0; i < 6; i++) {
            if ((bits >> i) & 1) {
                D_801064E0[i + row->unk6] = p[j++];
            }
        }
    }
}
