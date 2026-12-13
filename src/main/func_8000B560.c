/* func_8000B560: returns the address of the 216-byte record of row a (func_8000AE78), the one that a wrestler's
 * costumes share. Suggested name: wrestlerRecord(row).
 * - Rows 0x54 to 0x65 lie in the table D_80047E9C, when it is there (not 0).
 * - Rows 1 to 0x54 lie in the table D_80047E94.
 * - For any other row, or while D_80047E94 is 0, it returns the spare record D_800696C0. */
#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares D_80047E90, D_80047E94, D_80047EA0 and D_80047EA4 */
extern s32 D_80047EA0;
extern s32 D_80047EA4;
extern s32 D_80047E90;
extern s32 D_80047E94;
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80047E98 and D_80047E9C */
extern s32 D_80047E98;
extern s32 D_80047E9C;
#endif
extern char D_80069670[];
extern char D_800696C0[];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800007D4, func_80003BD0 and func_80003C94 */
void func_80003BD0(s32 *, s32);
s32 func_800007D4(s32);
void func_80003C94(s32 *, s32, s32);
#endif

void func_8000B1FC(void);

void func_8000B168(void);

char *func_8000B4B8(s32 a, s32 b);

char *func_8000B560(s32 a) {
    if ((u32)(a - 0x54) < 0x12 && D_80047E9C != 0) {
        return (char *)D_80047E9C + (a * 216 - 0x46E0);
    }
    if (D_80047E94 == 0 || a < 1 || a >= 0x55) {
        return D_800696C0;
    }
    return (char *)D_80047E94 + a * 216;
}
