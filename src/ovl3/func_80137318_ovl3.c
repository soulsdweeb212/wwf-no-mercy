#include "common.h"

typedef struct {
    u8 pad0[0x24];
    u16 unk24;
    u8 pad26[0x12];
} Stable;

s32 func_8000AEC8(s32, s32);
s32 func_801370FC_ovl3(s32);
s32 func_801373E4_ovl3(s32);
extern Stable D_800A9990[];

/* func_80137318_ovl3 - name: pickIndexInTeam(team, id)
 *
 * The place of wrestler id among the selectable, free members of team (counting only those), or 0.
 */
s32 func_80137318_ovl3(s32 arg0, s32 arg1) {
    Stable *st = &D_800A9990[arg0];
    s32 n = 0;
    s32 i;
    s32 id;

    for (i = 0; i < st->unk24; i++) {
        id = func_8000AEC8(arg0, i);
        if (func_801370FC_ovl3(id) != 0 && func_801373E4_ovl3(id) != 0) {
            if (id == arg1) {
                return n;
            }
            n++;
        }
    }
    return 0;
}
