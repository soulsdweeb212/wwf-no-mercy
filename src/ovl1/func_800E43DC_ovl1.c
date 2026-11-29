#include "common.h"

void bcopy(void *, void *, s32);
void func_80004EE8(void);
extern u8 *D_800F6134;
extern s32 D_801582C8[];

void func_800E43DC_ovl1(s32 arg0) {
    bcopy(&D_801582C8[arg0], D_800F6134 + (arg0 * 4 + 0x6BD0), 4);
    func_80004EE8();
}
