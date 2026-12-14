#include "common.h"

#define F(p, t, o) (*(t *)((u8 *)(p) + (o)))
extern u8 D_8009FDEC[];
extern u8 D_800A5FB8[];
#ifdef TARGET_PC
/* PC: D_8016AE14 is inside the records at D_8016AE10. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through the records. */
extern u8 D_8016AE10[];
#define D_8016AE14 ((u8 *)(D_8016AE10 + 0x4))
#else
extern u8 D_8016AE14[];
#endif

void func_800EC940(s32 arg0);

void func_800EC880(void *arg0, s32 arg1) {
    F(arg0, s16, 0x308) = arg1;
    F(arg0, s8, 0x304) = F(arg0, u16, 0x9E);
    if ((u32)(arg1 - 0x6B) < 5U) {
        arg1 += *(s32 *)(D_8016AE14 + F(arg0, s32, 0x3C) * 0xB4) * 5;
    }
    F(arg0, SLOT_OF(void), 0x310) = PTR_SLOT(D_800A5FB8 + 0x88 + arg1 * 36);
}
