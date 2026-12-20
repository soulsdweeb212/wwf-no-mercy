#include "common.h"

typedef struct {
    u8 pad0[4];
    u16 unk4[12];
} Unk800F8E90;

#ifdef TARGET_PC
/* PC: D_80097ED1 is the field +0x11 of the run record D_80097EC0 (port_decls.h, RunRecord), the only variable there. */
extern RunRecord D_80097EC0;
#define D_80097ED1 D_80097EC0.unk11
#else
extern u8 D_80097ED1;
#endif
extern Unk800F8E90 D_800F8E90[];

/* func_800ECC00_ovl1 - name: findGridCell(match)
 *
 * Returns the grid cell of match number `match` in the run kind's rows (D_800F8E90's row for run record +0x11, from
 * +4; see buildRunGrid): (row << 4) | column, or 0xFF when no row up to the first empty one holds it.
 */
s32 func_800ECC00_ovl1(s32 arg0) {
    u16 *p = D_800F8E90[D_80097ED1].unk4;
    s32 i;

    for (i = 0; i < 10; i++, p++) {
        if (p[0] == p[1]) {
            break;
        }
        if (arg0 < p[1] && arg0 >= p[0]) {
            return (i << 4) | (arg0 - p[0]);
        }
    }
    return 0xFF;
}
