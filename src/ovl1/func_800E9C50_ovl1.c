#include "common.h"

void func_80141284_ovl3(void *, s32, s32);
void func_800E99D0_ovl1(s32);
extern u16 *D_80106678;
#ifdef TARGET_PC
/* PC: overlay 2 uses 0x8015ACE4 for memory of its own (inside its frame bank D_8015A750); this file means overlay 3's
 * variable, which it reaches only beside overlay 3, the menus, whose function it calls (pc_rules 3.9; port_decls.h
 * declares it). */
#define D_8015ACE4 D_8015ACE4_ovl3
#else
extern u8 *D_8015ACE4;
#endif

void func_800E9C50_ovl1(s32 arg0) {
    func_80141284_ovl3(D_8015ACE4 + 0x440, 9, arg0);
    func_800E99D0_ovl1(D_80106678[arg0]);
}
