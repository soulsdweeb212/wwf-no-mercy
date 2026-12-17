#include "common.h"

void func_800E4BA4_ovl1(void);
void func_800E4BC8_ovl1(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800E51EC_ovl1 */
s32 func_800E51EC_ovl1(u8 *);
#endif
extern u8 *D_800F613C;
extern s32 D_80104BC8;
extern s32 D_80104BDC;

/* func_800E522C_ovl1 - name: pakDeleteFileAt(index)
 *
 * Takes the bus and deletes file index of the list (pakDeleteFile, func_800E51EC_ovl1). Returns -1 for an index out
 * of the list, else the libultra result.
 *
 * Worth knowing:
 *   - It does not free the bus when the index is bad (func_800E4BC8_ovl1 is skipped).
 */
s32 func_800E522C_ovl1(s32 arg0) {
    func_800E4BA4_ovl1();
    if (arg0 < 0 || arg0 >= D_80104BDC) {
        return -1;
    }
    D_80104BC8 = func_800E51EC_ovl1(D_800F613C + arg0 * 0x50);
    func_800E4BC8_ovl1();
    return D_80104BC8;
}
