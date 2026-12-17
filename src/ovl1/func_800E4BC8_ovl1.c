#include "common.h"

s32 func_80005C28();
#ifdef TARGET_PC
/* PC: D_800F6138 holds the address of the controllers' message queue (func_800E4BA4_ovl1), an s32 on the N64. */
extern s32 *D_800F6138;
#else
extern s32 D_800F6138;
#endif

/* func_800E4BC8_ovl1 - name: pakFreeBus()
 *
 * Frees the controllers' bus (func_80005C28) and clears D_800F6138.
 */
void func_800E4BC8_ovl1(void) {
    func_80005C28();
    D_800F6138 = 0;
}
