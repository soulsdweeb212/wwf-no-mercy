#include "common.h"

extern f32 D_80050690[][4];
extern u8 D_8007D796;
extern u8 D_8007D797;
extern s16 D_800A8968;
void func_8001B548(s16);
void func_8001E7A4(s32);
void func_8001F2D8(s16, f32, f32 *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80022B98 */
void func_80022B98(s16);
#endif

void func_8001B220(s32 arg0) {
    f32 v[4];
    s16 a = arg0;
    s16 i;
    D_8007D796 = 0;
    D_8007D797 = 0;
    func_80022B98(a);
    if ((a >= 10) & (a != 30)) {
        D_8007D797 = 1;
        func_8001E7A4(0);
        i = arg0 - 10;
        v[0] = D_80050690[i][0];
        v[1] = D_80050690[i][1];
        v[2] = D_80050690[i][2];
        D_800A8968 = arg0;
        v[3] = D_80050690[i][3];
        func_8001F2D8(i, 1.0f, v);
    } else {
        D_8007D796 = 1;
        func_8001B548(a);
    }
}
