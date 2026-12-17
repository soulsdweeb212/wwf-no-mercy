#include "common.h"

u16 *func_800DF3BC_ovl1(s32, s32);
extern u8 D_800F3684[];

/* func_800DD6F4_ovl1 - name: sheetString(sheet, index)
 *
 * The string index of a sheet resource, which starts with a table of 16-bit offsets; D_800F3684 when the sheet is not
 * loaded yet.
 */
void *func_800DD6F4_ovl1(s32 arg0, s32 arg1) {
    u16 *p;

    p = func_800DF3BC_ovl1(arg0, 0);
    if (p == NULL) {
        return D_800F3684;
    }
    return (u8 *)p + p[arg1];
}
