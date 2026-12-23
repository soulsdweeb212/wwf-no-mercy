#include "common.h"

#ifdef TARGET_PC
/* PC: the title and the text are addresses, which the N64 version takes in s32s (its callers pass char texts);
 * D_80150330 keeps the text's address for func_8011217C_ovl5 and func_80112ADC_ovl5, which read its bytes as u8. */
s32 func_80036AD0(u8 *buf, char *fmt, ...);
extern s32 D_801477C8;
extern u8 D_80150320[0x10];
extern u8 *D_80150330;
extern s32 D_80150334;
extern s32 D_80150338;

void func_80113B2C_ovl5(char *title, char *text, s32 minLength, s32 maxLength, s32 nextPage) {
    func_80036AD0(D_80150320, title);
    D_80150330 = (u8 *)text;
    D_80150338 = minLength;
    D_80150334 = maxLength;
    D_801477C8 = nextPage;
}
#else
s32 func_80036AD0(s32 *, s32);
extern s32 D_801477C8;
extern s32 D_80150320;
extern s32 D_80150330;
extern s32 D_80150334;
extern s32 D_80150338;

void func_80113B2C_ovl5(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    func_80036AD0(&D_80150320, arg0);
    D_80150330 = arg1;
    D_80150338 = arg2;
    D_80150334 = arg3;
    D_801477C8 = arg4;
}
#endif
