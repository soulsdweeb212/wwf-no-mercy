#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80007F94 and func_800DD740_ovl1 */
void func_80007F94(u8 *, u8 *);
u8 *func_800DD740_ovl1(s32);
#endif
extern s32 D_8014A3E4;
extern u8 D_80156770[6][0x40];
extern u16 D_80148804[][6];

/* func_80113700_ovl3 - name: loadTextLines(table, page)
 *
 * Fills the six lines of D_80156770 (0x40 bytes each) with the character texts of D_80148804[table] (an empty line for
 * a 0), unless they hold that table and page already (D_8014A3E4 == page + (table << 8)). For table 4 it cuts the third
 * line at page * 4 + 0x10. Returns D_80156770, or NULL when a text is missing.
 */
u8 *func_80113700_ovl3(s32 arg0, s32 arg1) {
    s32 i;
    u8 *s;

    if (D_8014A3E4 != arg1 + (arg0 << 8)) {
        for (i = 0; i < 6; i++) {
            if (D_80148804[arg0][i] == 0) {
                D_80156770[i][0] = 0;
            } else {
                s = func_800DD740_ovl1(D_80148804[arg0][i]);
                if (*s == 0) {
                    return NULL;
                }
                func_80007F94(D_80156770[i], s);
            }
        }
        if (arg0 == 4) {
            D_80156770[2][arg1 * 4 + 0x10] = 0;
        }
        D_8014A3E4 = arg1 + (arg0 << 8);
    }
    return D_80156770[0];
}
