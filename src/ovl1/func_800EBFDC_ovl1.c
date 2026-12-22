#include "common.h"

typedef struct {
    s32 v[4];
} Order;

typedef struct {
    u16 unk0[4];
    u8 unk8;
    u8 unk9;
} Arg;
#ifdef TARGET_PC
/* PC: Arg is this file's view of a row of the run record's +0x58 (port_decls.h, RunMatchLog): unk8 is the match's kind
 * and unk9 its result, single bytes on both machines. */
_Static_assert(sizeof(Arg) == sizeof(RunMatchLog) && offsetof(Arg, unk8) == offsetof(RunMatchLog, kind) &&
                   offsetof(Arg, unk9) == offsetof(RunMatchLog, result),
               "Arg follows RunMatchLog");
#endif

extern Order D_80103660;

/* func_800EBFDC_ovl1 - name: matchPlaceCode(place, matchLog)
 *
 * Returns the code of the wrestler in a place (0 to 3: the low two bits of place) of a match the run has played.
 * matchLog is that match's row of the run record's +0x58: four wrestler codes (u16), then the kind of match and its
 * result, one byte each. The kind and the result give the order of the four codes; a place the kind does not set
 * gives the first code. Places 0 and 1 seem to be the winning side and 2 and 3 the losing one (inferred).
 *
 * Terms:
 *   run record   D_80097EC0, the state of the run (a series of matches that overlay 1 leads the player through).
 *   code         a wrestler: low 12 bits the id, bits 12 and 13 the costume.
 *   kind         the kind of match (row byte 8): +0xD of the match's row of D_800F8FA4, which setupRunMatch
 *                (func_800EE640_ovl1) copies there. The cases follow the groups that setupRunMatch turns into the
 *                rule flags 1, 2, 4, 8 and 0x200 (inferred: one against one, two against two, three wrestlers, four
 *                wrestlers; 9 and 13 are the kinds whose codes func_800EE084_ovl1 sorts by time). Kind 4, which
 *                gets none of those flags there, goes with the first group here.
 *   result       row byte 9: func_80138360_ovl3's answer after the match, or 1 when func_800EE084_ovl1 has already
 *                put the codes in order (findNextRunMatch, func_800EE1F0_ovl1). 2 swaps the sides; for three
 *                wrestlers its bits 0-1 and 2-3 pick who is in place 0 and who in place 2; for kinds 9 and 13 any
 *                result but 0 swaps places 2 and 3, and 0 gives every place the first code.
 *
 * Worth knowing:
 *   - The order starts as four 0s (D_80103660), so every index into the codes is 0 to 3.
 *   - Callers: pickMatchOpponents (func_800EDFBC_ovl1, with places 4 and 5, so 0 and 1) and playedMatchCode
 *     (func_800EC168_ovl1).
 */
u16 func_800EBFDC_ovl1(s32 arg0, Arg *arg1) {
    Order t = D_80103660;

    switch (arg1->unk8) {
    case 0:
    case 4:
    case 5:
    case 10:
    case 14:
    case 15:
    case 17:
        if (arg1->unk9 == 2) {
            t.v[0] = 1;
            t.v[2] = 0;
        } else {
            t.v[0] = 0;
            t.v[2] = 1;
        }
        break;
    case 1:
    case 6:
        if (arg1->unk9 == 2) {
            t.v[0] = 2;
            t.v[1] = 3;
            t.v[2] = 0;
            t.v[3] = 1;
        } else {
            t.v[0] = 0;
            t.v[1] = 1;
            t.v[2] = 2;
            t.v[3] = 3;
        }
        break;
    case 2:
    case 7:
    case 11:
        switch (arg1->unk9 & 3) {
        case 2:
            t.v[0] = 1;
            break;
        case 3:
            t.v[0] = 2;
            break;
        default:
            t.v[0] = 0;
            break;
        }
        switch (arg1->unk9 & 0xC) {
        case 4:
            t.v[2] = 0;
            break;
        case 8:
            t.v[2] = 1;
            break;
        default:
            t.v[2] = 2;
            break;
        }
        break;
    case 3:
    case 8:
    case 12:
    case 16:
    case 18:
    case 19:
        if (arg1->unk9 == 2) {
            t.v[0] = 2;
            t.v[2] = 0;
            t.v[3] = 1;
        } else {
            t.v[0] = 0;
            t.v[1] = 1;
            t.v[2] = 2;
        }
        break;
    case 9:
    case 13:
        if (arg1->unk9 != 0) {
            t.v[0] = 0;
            t.v[1] = 1;
            t.v[2] = 3;
            t.v[3] = 2;
        }
        break;
    }
    return arg1->unk0[t.v[arg0 & 3]];
}
