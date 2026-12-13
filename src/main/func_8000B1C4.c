#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000093C */
s32 func_8000093C(s32);
#endif
s32 func_8000B250();
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80047EA0 */
extern s32 D_80047EA0;
#endif

void func_8000B1C4(void) {
    if (D_80047EA0 != 0) {
        func_8000093C(D_80047EA0);
        D_80047EA0 = 0;
    }
    func_8000B250();
}
