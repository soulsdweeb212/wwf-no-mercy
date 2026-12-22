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

/* func_800E4540_ovl1 - name: saveBlock6B83()
 *
 * Limits D_80090B94 to 99999990, packs D_800A9350 and D_80090B94 into +0x6B83 and +0x6B84 of the save image and saves
 * it (func_80004EE8).
 *
 * Worth knowing:
 *   - loadBlock6B83 (func_800E451C_ovl1) is the other way.
 */
void func_800E4540_ovl1(void) {
    if (D_80090B94 > 99999990) {
        D_80090B94 = 99999990;
    }
    D_800F6134[0x6B83] = D_800A9350;
#ifdef TARGET_PC
    /* PC: the save image keeps the N64's byte order, so the word is written big-endian (func_800E451C_ovl1 reads it). */
    WRITE_BE32(D_800F6134 + 0x6B84, D_80090B94);
#else
    *(s32 *) (D_800F6134 + 0x6B84) = D_80090B94;
#endif
    func_80004EE8();
}
