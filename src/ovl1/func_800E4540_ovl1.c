#include "common.h"

void func_80004EE8(void);
#ifdef TARGET_PC
/* PC: D_80090B94 is the s32 at +4 of D_80090B90, whose whole 0x10F4 bytes overlay 4 uses (docs/port.md, "Names inside
 * other objects"). */
extern u8 D_80090B90[];
#define D_80090B94 (*(s32 *)(D_80090B90 + 4))
#else
extern s32 D_80090B94;
#endif
extern u8 D_800A9350;
extern u8 *D_800F6134;

void func_800E4540_ovl1(void) {
    if (D_80090B94 > 99999990) {
        D_80090B94 = 99999990;
    }
    D_800F6134[0x6B83] = D_800A9350;
    *(s32 *) (D_800F6134 + 0x6B84) = D_80090B94;
    func_80004EE8();
}
