#include "common.h"

typedef struct {
    u16 unk0;
    u16 unk2;
} Unk8012588C;

#ifndef TARGET_PC /* on PC, D_8012588E is the field unk2 of the rows of D_8012588C (port_decls.h's WrestlerAction) */
extern u16 D_8012588E[];
#endif
extern s16 D_80125980[];

/* func_8010D97C_ovl2 - name: actionHeight(action)
 *
 * Returns the number D_80125980[n], where n is bits 12 and 13 of the action's flags (+2 of row action of D_8012588C,
 * 4 bytes a row; the C names that field D_8012588E).
 *
 * Worth knowing:
 *   - func_8010D9A4_ovl2 adds it to a wrestler's y; "height" is inferred from that.
 */
s16 func_8010D97C_ovl2(s32 arg0) {
#ifdef TARGET_PC
    /* PC: the N64 steps two u16 a row from D_8012588E, the field +0x02 of row 0 of D_8012588C: the PC reads
     * that row's unk2. */
    return D_80125980[(D_8012588C[arg0].unk2 >> 12) & 3];
#else
    return D_80125980[(D_8012588E[arg0 * 2] >> 12) & 3];
#endif
}
