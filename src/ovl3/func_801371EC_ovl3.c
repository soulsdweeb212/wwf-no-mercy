#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h defines Stable, the rows of D_800A9990 */
typedef struct {
    u8 pad0[0x24];
    u16 unk24;
    u8 pad26[0x12];
} Stable;
#endif

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000AEC8 */
s32 func_8000AEC8(s32, s32);
#endif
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

#ifdef TARGET_PC
    /* PC: port_decls.h's Stable names the count at +0x24 count. */
    for (i = 0; i < D_800A9990[arg0].count; i++) {
#else
    for (i = 0; i < D_800A9990[arg0].unk24; i++) {
#endif
        id = func_8000AEC8(arg0, i);
        if (func_801373E4_ovl3(id) != 0 && func_801370FC_ovl3(id) != 0 && func_8010A908_ovl3(id) >= 0) {
            return -1;
        }
    }
#ifdef TARGET_PC
    /* PC: as above. */
    if (D_8015B80C == 0x82 && D_800A9990[arg0].count < 9) {
#else
    if (D_8015B80C == 0x82 && D_800A9990[arg0].unk24 < 9) {
#endif
        return -1;
    }
    return 0;
}
