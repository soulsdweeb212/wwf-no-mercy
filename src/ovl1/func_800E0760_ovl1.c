#include "common.h"

typedef struct {
    s32 unk0;
    u8 *unk4;
    s32 unk8;
    s32 unkC;
} Entry;

extern Entry D_801056F0[];
extern u8 *D_80105B70;

/* func_800E0760_ovl1 - name: menuRow2Get(id, row)
 *
 * As func_800DF42C_ovl1, for the third table D_801056F0: row n lies at n * 0x830 in the block D_80105B70.
 */
u8 *func_800E0760_ovl1(s32 arg0, s32 arg1) {
    if (arg0 == -1) {
        return NULL;
    }
    if (D_801056F0[arg1].unk0 != arg0) {
        D_801056F0[arg1].unk0 = arg0;
        D_801056F0[arg1].unkC |= 1;
        return NULL;
    }
    D_801056F0[arg1].unk4 = D_80105B70;
    if (arg1 != 0) {
        D_801056F0[arg1].unk4 = D_80105B70 + arg1*0x830;
    }
    return D_801056F0[arg1].unk4;
}
