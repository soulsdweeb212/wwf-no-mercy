#include "common.h"

s32 func_800030F4();
s32 func_8000A5C4();
s32 func_8000B314();
s32 func_80025BA8();
s32 func_800DA710_ovl1(s32);
s32 func_800DD298_ovl1();
s32 func_800DEC5C_ovl1();
s32 func_800DF608_ovl1(s32);
s32 func_800E4AC0_ovl1();
s32 func_800E7404_ovl1();
s32 func_8010677C_ovl2();
extern u8 D_80097FD8;

/* func_800DA26C_ovl1 - name: frontEndEnd()
 *
 * Ends the front end: calls the second entry of the overlay in slot 2 (0x8010677C), frees the cache with its blocks,
 * the pages and the save data's tables, and calls func_80025BA8.
 */
void func_800DA26C_ovl1(void) {
    func_800030F4();
    func_800DA710_ovl1(0);
    func_8010677C_ovl2();
    func_800DF608_ovl1(1);
    func_8000A5C4();
    func_800E4AC0_ovl1();
    func_800DD298_ovl1();
    if (D_80097FD8 != 2) {
        func_800DEC5C_ovl1();
    }
    func_800E7404_ovl1();
    func_8000B314();
    func_80025BA8();
}
