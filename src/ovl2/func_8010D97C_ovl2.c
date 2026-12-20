#include "common.h"

typedef struct {
    u16 unk0;
    u16 unk2;
} Unk8012588C;

extern u16 D_8012588E[];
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
    return D_80125980[(D_8012588E[arg0 * 2] >> 12) & 3];
}
