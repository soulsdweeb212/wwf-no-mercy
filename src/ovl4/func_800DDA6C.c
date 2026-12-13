#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DCC74 */
s32 func_800DCC74(s32 *);
#endif
extern s32 D_80144890;
extern s16 D_80154630;
extern s16 D_80154632;
extern s16 D_80154634;

void func_800DDA6C(void) {
    if (D_80154632 != D_80154634) {
        D_80154634 = D_80154632;
        func_800DCC74(&D_80144890);
        D_80154630 = 0;
    }
}
