/* func_8000B4B8: returns the address of the 78-byte record of row a (func_8000AE78) and costume b (0 to 3).
 * Suggested name: costumeRecord(row, costume).
 * - Rows 0x54 to 0x65 lie in the table D_80047E98, when it is there (not 0).
 * - Rows 1 to 0x54 lie in the table D_80047E90, four records to a row.
 * - For any other row, or while D_80047E90 is 0, it returns the spare record D_80069670. */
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

char *func_8000B4B8(s32 a, s32 b) {
    if ((u32)(a - 0x54) < 0x12 && D_80047E98 != 0) {
        return (char *)D_80047E98 + ((a - 0x54) * 4 + (b & 3)) * 78;
    }
    if (D_80047E90 == 0 || a < 1 || a >= 0x55) {
        return D_80069670;
    }
    return (char *)D_80047E90 + (a * 4 + (b & 3)) * 78;
}

