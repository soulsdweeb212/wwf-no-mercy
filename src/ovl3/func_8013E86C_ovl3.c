#include "common.h"

typedef struct {
    u8 pad0[0x74];
    s16 unk74;
    u8 pad76[0x88 - 0x76];
} Part;

typedef struct {
    s32 col;
    s32 row;
    s32 unk8;
    s32 unkC;
} Cur;

extern Part *D_8015A804;
extern u16 D_8015A7FA;
extern Cur D_801582A0;

void func_8013E86C_ovl3(s32 arg0) {
    Part *p = D_8015A804;
    s32 day;

    if (D_8015A7FA == 1 && D_801582A0.unkC == 2 && D_801582A0.row < 6) {
        day = D_801582A0.row * 7 + 1;
        if (p[8].unk74 < D_801582A0.col + day) {
            if (arg0 < 0) {
                D_801582A0.col = (p[8].unk74 - 1) % 7;
            } else {
                D_801582A0.col = 0;
            }
        }
    }
}
