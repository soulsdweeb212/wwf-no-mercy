#include "common.h"

#ifdef TARGET_PC
/* PC: D_8010555A, D_801582A8 and D_801582AC are no variables of their own: D_8010555A is the second of the text
 * entry's two buffers of 0x22 bytes at D_80105538 (func_8013DEE4_ovl3), D_801582A8 and D_801582AC the text id (+0x8)
 * and the position (+0xC) of the menus' cursor D_801582A0 (four s32). */
extern u8 D_80105538[2][0x22];
#define D_8010555A D_80105538[1]
extern s32 D_801582A0[4];
#define D_801582A8 D_801582A0[2]
#define D_801582AC D_801582A0[3]
/* PC: port_decls.h declares func_8013DDB8_ovl3 (it returns a u8). */
#else
extern u8 D_8010555A[];
extern s32 D_801582A8;
extern s32 D_801582AC;
s32 func_8013DDB8_ovl3(s32);
#endif

/* func_8013ECF0_ovl3 - name: canMoveCursorOn()
 *
 * Returns -1 when the text entry's cursor (D_801582AC) can move right: it is before the last place
 * (func_8013DDB8_ovl3 less one) and the character under it is not the end (0). Else 0.
 */
s32 func_8013ECF0_ovl3(void) {
    if (D_801582AC >= func_8013DDB8_ovl3(D_801582A8) - 1) {
        return 0;
    }
    return -(D_8010555A[D_801582AC] != 0);
}
