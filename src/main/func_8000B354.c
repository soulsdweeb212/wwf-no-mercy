#include "common.h"

extern s32 func_800007D4();
extern void func_8000B168();
extern void func_8000B1C4();
extern void func_8000B834();
extern void func_8000B914();
extern void bzero();
extern s32 D_80047E98;
extern s32 D_80047E9C;

/* func_8000B354 - name: buildDefaultCreatedRecords()
 *
 * Allocates and fills the default records of the 0x12 wrestlers 0xB01 to 0xB12 (inferred: the created-wrestler
 * slots): D_80047E98, 0x15F0 bytes, gets four 78-byte costume records each (func_8000B834), and D_80047E9C, 0xF30
 * bytes, one 216-byte record each (func_8000B914). Both are cleared first. func_8000B168 loads what func_8000B834
 * reads (resource 1, into D_80047EA0) and func_8000B1C4 frees it afterwards.
 *
 * Worth knowing:
 *   - Called by overlay 5's func_80107200_ovl5, which also calls func_8000B468 to free the two blocks.
 */
void func_8000B354(void) {
    s32 s1;
    s32 s0;
    s32 s2;
    s32 s3;
    s32 s4;

    s3 = func_800007D4(0x15F0);
    D_80047E98 = s3;
    s4 = func_800007D4(0xF30);
    D_80047E9C = s4;
    bzero(D_80047E98, 0x15F0);
    bzero(D_80047E9C, 0xF30);
    func_8000B168();
    for (s2 = 0; s2 < 0x12; s2++, s4 += 0xD8) {
        s1 = (s2 % 18) + 0xB01;
        for (s0 = 0; s0 < 4; s0++, s3 += 0x4E) {
            func_8000B834(s1, s0, s3);
        }
        func_8000B914(s1, s4);
    }
    func_8000B1C4();
}
