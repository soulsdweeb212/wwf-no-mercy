#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name these overlay 3 variables D_80158360_ovl3, D_801581C0_ovl3 and D_8015B9E0_ovl3 (they lie
 * where overlay 2 has memory of its own); overlay 3 uses the same names, so both reach one variable each. */
#define D_80158360 D_80158360_ovl3
#define D_801581C0 D_801581C0_ovl3
#define D_8015B9E0 D_8015B9E0_ovl3
#endif

typedef struct S800AA050 {
    char pad0[0x38];
    s8 unk38;
} S800AA050;

extern S800AA050 D_800AA050;
extern s16 D_801581C0;
#ifdef TARGET_PC
/* PC: D_801595B2 is a place inside the screens D_80158360 (port_decls.h; a u16, and this file only stores 0 in it). */
#define D_801595B2 (D_80158360[15].unkA)
#else
extern s16 D_801595B2;
#endif
extern s32 D_8015B9E0;

s32 func_801391B0_ovl3(s32);
void func_8013922C_ovl3(s32);
s32 func_8013A0A4_ovl3(s32);

void func_80139DCC_ovl3(void) {
    func_8013922C_ovl3(D_800AA050.unk38);
    func_801391B0_ovl3(0);
    func_8013A0A4_ovl3(0x643);
    D_801595B2 = 0;
    D_801581C0 = 0;
    D_8015B9E0 = 0x413;
}
