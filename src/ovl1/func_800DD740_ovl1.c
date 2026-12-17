#include "common.h"

#ifdef TARGET_PC
/* PC: the types of func_800DD6F4_ovl1's definition (the sheet's id is an s32 there, a u16 here). */
void *func_800DD6F4_ovl1(s32, s32);
#else
void *func_800DD6F4_ovl1(u16, s32);
#endif
extern void *D_800F3290[];
extern u8 D_800F3684[];
extern u16 D_800F3938[]; /* triples: first id, last id, sheet */

void *func_800DD740_ovl1(s32 arg0) {
    s32 i;

    if ((u32) (arg0 - 0xF0CE) < 0xFD) {
        return D_800F3290[arg0 - 0xF0CE];
    }
    for (i = 0; i < 0xF; i++) {
        if (arg0 >= D_800F3938[i * 3] && arg0 <= D_800F3938[i * 3 + 1]) {
            return func_800DD6F4_ovl1(D_800F3938[i * 3 + 2], arg0 - D_800F3938[i * 3]);
        }
    }
    return D_800F3684;
}
