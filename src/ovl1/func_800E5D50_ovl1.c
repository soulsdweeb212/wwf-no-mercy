#include "common.h"

#ifdef TARGET_PC
/* PC: port_decls.h declares func_8000093C. D_80106128 holds the address of the heap block that func_800E5C30_ovl1
 * allocates, so it is a pointer. */
extern void *D_80106128;
#else
s32 func_8000093C(s32);
extern s32 D_80106128;
#endif

/* Frees the priority/resource request table. */
void func_800E5D50_ovl1(void) {
    func_8000093C(D_80106128);
}
