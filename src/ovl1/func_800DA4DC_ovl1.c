#include "common.h"

void func_80003094(void);
void func_800DA494_ovl1(void);
extern u64 D_800F2960;
extern u64 D_800F2968;

u32 func_800DA4DC_ovl1(void) {
    D_800F2968 = D_800F2960;
    func_80003094();
    func_800DA494_ovl1();
    return (D_800F2960 - D_800F2968 + 0x208D) / 0x411A;
}
