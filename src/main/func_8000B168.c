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

void func_8000B168(void) {
#ifdef TARGET_PC
    /* PC: v is a heap block's address, an s32 on the N64. func_80003C94 returns its descriptor, which the N64 callers
     * give a buffer for in a0. */
    ResDesc a;

    if (D_80047EA0 == NULL) {
        func_80003BD0(&a, 1);
        D_80047EA0 = func_800007D4(a.size);
        if (D_80047EA0 != NULL) {
            func_80003C94(1, D_80047EA0);
        }
    }
#else
    s32 a[4];
    s32 b[4];
    s32 v;
    if (D_80047EA0 == 0) {
        func_80003BD0(a, 1);
        v = func_800007D4(a[2]);
        D_80047EA0 = v;
        if (v != 0) {
            func_80003C94(b, 1, v);
        }
    }
#endif
    func_8000B1FC();
}


