#include "common.h"

typedef struct {
    u8 pad0[0x10];
    u16 unk10;
} Unk54;

#ifdef TARGET_PC
/* PC: D_80097ED2 is +0x12 of the run record D_80097EC0 (port_decls.h, RunRecord). D_80097F14 is its +0x54, which on the
 * PC holds the current match's row number in D_800F8FA4, not the row's address. */
extern RunRecord D_80097EC0;
#define D_80097ED2 D_80097EC0.unk12
#define D_80097F14 (&D_800F8FA4[D_80097EC0.matchRow])
#else
extern u8 D_80097ED2;
extern Unk54 *D_80097F14;
#endif

/* func_800EEB0C_ovl1 - name: matchNamesRunValue()
 *
 * Returns -1 when the current match's flags (+0x10, bits 4 to 7: 1 to 4) name the value of run record +0x12 (0 to
 * 3), else 0.
 */
s32 func_800EEB0C_ovl1(void) {
    switch (D_80097F14->unk10 & 0xF0) {
        case 0x10:
            if (D_80097ED2 == 0) {
                return -1;
            }
            break;
        case 0x20:
            if (D_80097ED2 == 1) {
                return -1;
            }
            break;
        case 0x30:
            if (D_80097ED2 == 2) {
                return -1;
            }
            break;
        case 0x40:
            if (D_80097ED2 == 3) {
                return -1;
            }
            break;
    }
    return 0;
}
