#include "common.h"

#ifdef TARGET_PC
/* PC: port_decls.h declares func_8000093C. D_800F613C holds the address of the list of the Controller Pak's files
 * (func_800E4F80_ovl1), an s32 on the N64; func_800E522C_ovl1 declares it so. */
extern u8 *D_800F613C;
#else
s32 func_8000093C(s32);                            /* extern */
extern s32 D_800F613C;
#endif

/* func_800E511C_ovl1 - name: pakFreeFileList()
 *
 * Frees the Controller Pak's file list D_800F613C (pakListFiles, func_800E4F80_ovl1).
 */
void func_800E511C_ovl1(void) {
    if (D_800F613C != 0) {
        func_8000093C(D_800F613C);
        D_800F613C = 0;
    }
}
