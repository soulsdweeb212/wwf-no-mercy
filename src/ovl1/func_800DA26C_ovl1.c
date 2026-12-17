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
#ifdef TARGET_PC
/* PC: port_decls.h declares overlay 2's second entry, func_8010677C_ovl2; these are the second entries of overlays 3
 * and 5, which can be loaded at 0x8010677C instead of overlay 2. */
void func_8010677C_ovl3(void);
void func_8010677C_ovl5(void);
#else
s32 func_8010677C_ovl2();
#endif
extern u8 D_80097FD8;

/* func_800DA26C_ovl1 - name: frontEndEnd()
 *
 * Ends the front end: calls the second entry of the overlay in slot 2 (0x8010677C), frees the cache with its blocks,
 * the pages and the save data's tables, and calls func_80025BA8.
 */
void func_800DA26C_ovl1(void) {
    func_800030F4();
    func_800DA710_ovl1(0);
#ifdef TARGET_PC
    /* PC: 0x8010677C is the second entry of the overlay in slot 2, overlay 2, 3 or 5. The PC calls the loaded one's
     * function by name (pc_rules.md 3.14). */
    s32 loaded = port_loaded_overlay(PORT_SLOT_2);
    switch (loaded) {
    case 2:
        func_8010677C_ovl2();
        break;
    case 3:
        func_8010677C_ovl3();
        break;
    case 5:
        func_8010677C_ovl5();
        break;
    default:
        port_fatal("func_800DA26C_ovl1: overlay %d in slot 2 has no entry at 0x8010677C", loaded);
    }
#else
    func_8010677C_ovl2();
#endif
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
