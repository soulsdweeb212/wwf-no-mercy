#include "common.h"

typedef struct {
    u8 unk0[0xC];
} Unk800F5E78;

void bcopy(void *, void *, s32);
void func_800E2838_ovl1(u8 *);
extern Unk800F5E78 D_800F5E78[];
extern u8 *D_800F6134;

void func_800E2B44_ovl1(s32 arg0, u8 *arg1) {
    if (arg0 >= 0x4B) {
        arg0 -= 0x4B;
        func_800E2838_ovl1(D_800F6134 + (arg0 * 4 + 0x6E28));
        *arg1 = arg0;
    } else {
        bcopy(&D_800F5E78[arg0], arg1, 0xC);
    }
}
