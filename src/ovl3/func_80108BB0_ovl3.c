#include "common.h"

#ifdef TARGET_PC
/* PC: port_decls.h declares func_8000093C, D_8015562C and D_80155638. The two others hold the addresses of heap blocks
 * too (func_80108B10_ovl3 allocates them). */
extern void *D_80155624;
extern void *D_80155628;
#else
s32 func_8000093C(s32);
extern s32 D_80155624;
extern s32 D_80155628;
extern s32 D_8015562C;
extern s32 D_80155638;
#endif

void func_80108BB0_ovl3(void) {
    func_8000093C(D_80155638);
    func_8000093C(D_8015562C);
    func_8000093C(D_80155624);
    func_8000093C(D_80155628);
}
