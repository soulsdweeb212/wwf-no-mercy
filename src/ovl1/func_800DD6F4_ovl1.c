#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DF3BC_ovl1 */
u16 *func_800DF3BC_ovl1(s32, s32);
#endif
extern u8 D_800F3684[];

/* func_800DD6F4_ovl1 - name: sheetString(sheet, index)
 *
 * The string index of a sheet resource, which starts with a table of 16-bit offsets; D_800F3684 when the sheet is not
 * loaded yet.
 */
#ifdef TARGET_PC
/* PC: the sheet is a resource that func_800DF3BC_ovl1 returns as a pointer; it starts with a table of 16-bit offsets,
 * which the port turns into the PC's byte order when it loads the sheet (step 16's decision on resources). */
void *func_800DD6F4_ovl1(s32 arg0, s32 arg1) {
    u16 *sheet;

    sheet = func_800DF3BC_ovl1(arg0, 0);
    if (sheet == NULL) {
        return D_800F3684;
    }
    return (u8 *)sheet + sheet[arg1];
}
#else
void *func_800DD6F4_ovl1(s32 arg0, s32 arg1) {
    u16 *p;

    p = func_800DF3BC_ovl1(arg0, 0);
    if (p == NULL) {
        return D_800F3684;
    }
    return (u8 *)p + p[arg1];
}
#endif
