#include "common.h"

typedef struct {
    u8 pad0[0x24];
    u16 unk24;
    u8 pad26[0x12];
} Stable;

s32 func_8000AEC8(s32, s32);
s32 func_801370FC_ovl3(s32);
s32 func_801373E4_ovl3(s32);
s32 func_8010A908_ovl3(s32);
extern Stable D_800A9990[];
extern s32 D_8015B80C;

/* func_801371EC_ovl3 - name: teamHasPick(team)
 *
 * -1 when a member of team (teamMemberId) is free (func_801373E4_ovl3), selectable (wrestlerSelectable) and has a
 * place (func_8010A908_ovl3 0 or more), or when D_8015B80C is 0x82 and the team has fewer than 9 members; else 0.
 */
s32 func_801371EC_ovl3(s32 arg0) {
    s32 i;
    s32 id;

    for (i = 0; i < D_800A9990[arg0].unk24; i++) {
        id = func_8000AEC8(arg0, i);
        if (func_801373E4_ovl3(id) != 0 && func_801370FC_ovl3(id) != 0 && func_8010A908_ovl3(id) >= 0) {
            return -1;
        }
    }
    if (D_8015B80C == 0x82 && D_800A9990[arg0].unk24 < 9) {
        return -1;
    }
    return 0;
}
