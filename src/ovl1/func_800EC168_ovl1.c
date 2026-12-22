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

u16 func_800EC168_ovl1(s32 arg0) {
    u16 *row;

    row = D_80097EC0.unk58[(arg0 & 0xF0) >> 4];
    if (arg0 & 4) {
        return func_800EBFDC_ovl1(arg0, row);
    }
    return row[arg0 & 0xF];
}
