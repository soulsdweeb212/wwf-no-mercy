#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800105B4 */
void func_800105B4(void *, s32, u32);
#endif
extern s32 D_8007BBAC, D_8007BCB4, D_8007BFC4;
extern u8 D_800501B0[], D_8007BBB0[], D_8007BCB8[], D_8007BFC8[];
extern u8 D_8007C0A0[2][0x9C];
extern u8 D_8007C1E0[2][0x1D4];
extern s32 D_8007C1D8[2], D_8007C588[2], D_8007CE80[2], D_8007C098[2];
extern u8 D_8007C590[2][0x478], D_8007CE90[2][0x478];
extern s16 D_8007D798;

void func_8001D354(void) {
    u32 i;
    func_800105B4(D_8007BBB0, D_8007BBAC, 5);
    D_8007BBAC = 0;
    func_800105B4(D_8007BCB8, D_8007BCB4, 15);
    D_8007BCB4 = 0;
    func_800105B4(D_8007BFC8, D_8007BFC4, D_800501B0[D_8007D798]);
    D_8007BFC4 = 0;
    for (i = 0; i < 2; i++) {
        func_800105B4(D_8007C0A0[i], D_8007C098[i], 3);
        D_8007C098[i] = 0;
        func_800105B4(D_8007C1E0[i], D_8007C1D8[i], 9);
        D_8007C1D8[i] = 0;
        func_800105B4(D_8007C590[i], D_8007C588[i], 0x16);
        D_8007C588[i] = 0;
        func_800105B4(D_8007CE90[i], D_8007CE80[i], 0x16);
        D_8007CE80[i] = 0;
    }
}
