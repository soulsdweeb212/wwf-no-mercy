#include "common.h"

#ifdef TARGET_PC
/* PC: port_decls.h declares func_8000093C. D_800F612C and D_800F6130 hold the addresses of the two heap blocks that
 * func_800E4450_ovl1 allocates, s32s on the N64; they are declared as func_800E4450_ovl1 declares them. */
extern void *D_800F612C;
extern u8 *D_800F6130;
#else
s32 func_8000093C(s32);
extern s32 D_800F612C;
extern s32 D_800F6130;
#endif

/* func_800E44C0_ovl1 - name: freeTables612C()
 *
 * Frees the two blocks of allocTables612C (func_800E4450_ovl1) and clears their pointers.
 */
void func_800E44C0_ovl1(void) {
    if (D_800F612C != 0) {
        func_8000093C(D_800F612C);
        D_800F612C = 0;
        func_8000093C(D_800F6130);
        D_800F6130 = 0;
    }
}
