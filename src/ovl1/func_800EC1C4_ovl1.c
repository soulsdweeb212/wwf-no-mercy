#include "common.h"

#ifdef TARGET_PC
/* PC: D_80097EEC (+0x2C, the four wrestler ids) and D_80097F18 (+0x58, the rows of the matches) are fields of the run
 * record D_80097EC0 (port_decls.h, RunRecord), the only variable there. The PC reads the rows through their type,
 * RunMatchLog (below). */
extern RunRecord D_80097EC0;
#define D_80097EEC D_80097EC0.unk2C
#else
extern u16 D_80097EEC[];
extern u16 D_80097F18[10][5];
#endif
extern u16 D_800BD4D0[];

/* func_800EC1C4_ovl1 - name: isWrestlerUsed(code)
 *
 * Returns 0 when the id code & 0xFFF is one of the first four codes of the run record at +0x2C, one of the four
 * entrants of any of the run's ten matches (run record +0x58, five numbers a match, the first four compared), or one
 * of the 0x65 wrestlers of D_800BD4D0; else -1.
 */
s32 func_800EC1C4_ovl1(s32 arg0) {
    s32 i;
    s32 j;

    arg0 &= 0xFFF;
    for (j = 0; j < 4; j++) {
        if (arg0 == D_80097EEC[j]) {
            return 0;
        }
    }
    for (j = 0; j < 10; j++) {
        for (i = 0; i < 4; i++) {
#ifdef TARGET_PC
            /* PC: entrant i of match j's row, the N64's D_80097F18[j][i] (port_decls.h, RunMatchLog). */
            if (arg0 == (D_80097EC0.unk58[j].entrants[i] & 0xFFF)) {
#else
            if (arg0 == (D_80097F18[j][i] & 0xFFF)) {
#endif
                return 0;
            }
        }
    }
    for (j = 0; j < 0x65; j++) {
        if (arg0 == D_800BD4D0[j]) {
            return 0;
        }
    }
    return -1;
}
