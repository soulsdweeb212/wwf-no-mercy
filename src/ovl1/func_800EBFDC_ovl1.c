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
