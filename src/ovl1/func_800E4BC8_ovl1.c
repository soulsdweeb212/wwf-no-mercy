#include "common.h"

s32 func_80005C28();
extern s32 D_800F6138;

/* func_800E4BC8_ovl1 - name: pakFreeBus()
 *
 * Frees the controllers' bus (func_80005C28) and clears D_800F6138.
 */
void func_800E4BC8_ovl1(void) {
    func_80005C28();
    D_800F6138 = 0;
}
