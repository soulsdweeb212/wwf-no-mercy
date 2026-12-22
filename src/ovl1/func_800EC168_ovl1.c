#include "common.h"

typedef struct {
    u8 pad0[0x58];
    u16 unk58[10][5];
} Unk80097EC0;
#ifdef TARGET_PC
/* PC: this view of the run record reads one of the four codes of a row of +0x58, the entrants of port_decls.h's
 * RunMatchLog; the rows lie where RunRecord's do. */
_Static_assert(offsetof(Unk80097EC0, unk58) == offsetof(RunRecord, unk58) &&
                   sizeof(Unk80097EC0) == offsetof(RunRecord, unkBC),
               "Unk80097EC0 follows RunRecord");
#endif

s32 func_800EBFDC_ovl1(s32, u16 *);
extern Unk80097EC0 D_80097EC0;

/* func_800EC168_ovl1 - name: playedMatchCode(code)
 *
 * The wrestler that an entrant code of the kind 0x83xx stands for: bits 4 to 7 pick a match the run has played (a
 * row of the run record D_80097EC0's +0x58, 10 bytes a row). With bit 2 set it is the wrestler in place code & 3 of
 * that match (matchPlaceCode, func_800EBFDC_ovl1), else the u16 at index code & 0xF of the row.
 *
 * Worth knowing:
 *   - The codes of this kind in overlay 1's table D_800FBE68 are 0x8301, 0x8306, 0x8307, 0x8331, 0x8351, 0x8353 to
 *     0x8356 and 0x8361, so a plain index is 1 or 3, always one of the row's four wrestler codes.
 *   - Only func_800EC354_ovl1 calls it (its case 0x8300).
 *   - The file declares func_800EBFDC_ovl1 as returning an s32; this function returns the answer as a u16.
 */
u16 func_800EC168_ovl1(s32 arg0) {
    u16 *row;

    row = D_80097EC0.unk58[(arg0 & 0xF0) >> 4];
    if (arg0 & 4) {
        return func_800EBFDC_ovl1(arg0, row);
    }
    return row[arg0 & 0xF];
}
