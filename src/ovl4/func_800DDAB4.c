#include "common.h"

#ifdef TARGET_PC
/* PC: port_decls.h declares D_80158E90 as a pointer to u32, and it is compared with this variable's address. */
extern u32 D_80144890;
#else
extern s32 D_80144890;
#endif
extern s16 D_80154630;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80158E90 */
extern s32 D_80158E90;
#endif
extern s16 D_801594D4;
extern s16 D_801594DC;

void func_800DDAB4(void) {
    if (D_80154630 >= 0) {
        D_80154630 += 1;
        if (D_80158E90 != &D_80144890) {
            D_80154630 = -1;
            D_801594D4 = 0;
            D_801594DC = 1;
        }
    }
}
