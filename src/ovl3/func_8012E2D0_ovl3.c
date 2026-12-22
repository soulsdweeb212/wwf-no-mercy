#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E218_ovl3 */
s32 func_8012E218_ovl3();
#endif
extern s32 D_8015B80C;

#ifdef TARGET_PC
/* PC: the N64 version takes no parameter and passes the a0 its callers set (a menu entry's +0x60) on to
 * func_8012E218_ovl3 unchanged (asm: no write of a0 before the jal). The PC version takes it and passes it. */
void func_8012E2D0_ovl3(s32 row) {
    func_8012E218_ovl3(row);
    D_8015B80C = 0;
}
#else
void func_8012E2D0_ovl3(void) {
    func_8012E218_ovl3();
    D_8015B80C = 0;
}
#endif
