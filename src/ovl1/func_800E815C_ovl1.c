#include "common.h"

typedef struct {
    u8 unk0;
    s8 unk1;
    s8 unk2;
    s32 unk4;
} Unk800F880C;

Unk800F880C *func_800E859C_ovl1(s32, s32);
extern u8 D_800F6724[];
extern u16 *D_8010642C;
extern u16 *D_801064A8;
extern u16 *D_80106678;

void func_800E815C_ovl1(s32 arg0, s32 arg1) {
    Unk800F880C *r;
    s32 i;
    s32 a1;

    r = func_800E859C_ovl1(-1, D_80106678[arg1]);
    D_801064A8[arg0] &= 0x8000;
    D_801064A8[arg0] |= D_8010642C[arg1] & 0xFFF;
    if (r->unk4 & 0x1E80) {
        i = 0;
    } else {
        if (r->unk2 != 0) {
            D_801064A8[arg0] |= 0x2000;
        }
        if (r->unk1 != 0) {
            D_801064A8[arg0] |= 0x4000;
        }
    }
    D_801064A8[arg0] |= 0x1000;
    a1 = arg1;
    if (arg1 == 0) {
        a1 = 1;
    }
    for (i = 0; D_800F6724[i] != 0; i += 2) {
        if (D_800F6724[i] == arg0) {
            func_800E815C_ovl1(D_800F6724[i + 1], a1);
            break;
        }
    }
    if (arg0 == 0x2D) {
        if (arg1 == 0) {
            if (D_801064A8[0x2E] & 0xFFF) {
                func_800E815C_ovl1(0x2E, 0);
            }
        } else {
            if (!(D_801064A8[0x2E] & 0xFFF)) {
                func_800E815C_ovl1(0x2E, 1);
            }
        }
    } else if (arg0 == 0x2E) {
        if (arg1 == 0) {
            if (D_801064A8[0x2D] & 0xFFF) {
                func_800E815C_ovl1(0x2D, 0);
            }
        } else {
            if (!(D_801064A8[0x2D] & 0xFFF)) {
                func_800E815C_ovl1(0x2D, 1);
            }
        }
    }
}
