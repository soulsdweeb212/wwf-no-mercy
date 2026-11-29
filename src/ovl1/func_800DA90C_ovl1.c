#include "common.h"

typedef struct {
    u8 pad0[3];
    u8 unk3;
} Pad;

typedef struct {
    Pad *unk0;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u16 unkA;
} E8009EDA0;

void bcopy(void *, void *, s32);
void func_80005818(s32);
void func_800DA7A4_ovl1(s32);
extern E8009EDA0 D_8009EDA0[];
extern s32 D_800F2954;
extern s32 D_80104CFC;
extern s32 D_801059F4;
extern u8 D_80106328[4][16];
extern s16 D_80106498;
extern E8009EDA0 D_80106638;
extern u16 D_80106640;
extern u16 D_80106646[];

void func_800DA90C_ovl1(void) {
    s32 i;
    s32 j;
    s32 n;

    func_80005818(1);
    n = D_80104CFC;
    if (n != D_801059F4) {
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 16; j++) {
                D_80106328[i][j] = 0;
            }
        }
        D_801059F4 = n;
    }
    for (i = 0, D_800F2954 = 0; i < 4; i++) {
        if (D_8009EDA0[i].unk0->unk3 == 0 && D_800F2954 == i) {
            D_800F2954 = i + 1;
        }
        D_80106646[i] = 0;
        for (j = 0; j < 16; j++) {
            if ((D_8009EDA0[i].unk6 >> j) & 1) {
                D_80106646[i] |= 1 << j;
                D_80106328[i][j] = 4;
            } else if ((D_8009EDA0[i].unk4 >> j) & 1) {
                if (D_80106328[i][j]-- & 0x80) {
                    D_80106646[i] |= 1 << j;
                    D_80106328[i][j] = 1;
                }
            }
        }
    }
    if (n >= 4) {
        func_800DA7A4_ovl1(n);
    } else {
        bcopy(&D_8009EDA0[n], &D_80106638, 0xC);
        D_80106640 = D_80106646[n];
    }
    D_80106498 = 0;
}
