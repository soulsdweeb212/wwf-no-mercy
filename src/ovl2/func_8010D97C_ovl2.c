#include "common.h"

typedef struct {
    u16 unk0;
    u16 unk2;
} Unk8012588C;

#ifndef TARGET_PC /* on PC, D_8012588E is the field unk2 of the rows of D_8012588C (port_decls.h's WrestlerAction) */
extern u16 D_8012588E[];
#endif
extern s16 D_80125980[];

s16 func_8010D97C_ovl2(s32 arg0) {
#ifdef TARGET_PC
    /* PC: the N64 steps two u16 a row from D_8012588E, the field +0x02 of row 0 of D_8012588C: the PC reads
     * that row's unk2. */
    return D_80125980[(D_8012588C[arg0].unk2 >> 12) & 3];
#else
    return D_80125980[(D_8012588E[arg0 * 2] >> 12) & 3];
#endif
}
