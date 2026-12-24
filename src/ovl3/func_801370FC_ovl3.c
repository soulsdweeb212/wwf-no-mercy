#include "common.h"

s32 func_8000AE78(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800D9AB0_ovl1 */
u8 func_800D9AB0_ovl1(s16, s16, s16);
#endif
u8 *func_8000A830(s32, s32);
s32 func_8003D7C0(u8 *);

/* func_801370FC_ovl3 - name: wrestlerSelectable(id)
 *
 * 1 when wrestler id has a row (func_8000AE78), is open (func_800D9AB0_ovl1(0, id, 0)) and has a non-empty text
 * (func_8000A830(id, 0)); else 0.
 */
s32 func_801370FC_ovl3(s32 arg0) {
    if (func_8000AE78(arg0) == 0 || func_800D9AB0_ovl1(0, arg0, 0) == 0) {
        return 0;
    }
    return func_8003D7C0(func_8000A830(arg0, 0)) != 0;
}
