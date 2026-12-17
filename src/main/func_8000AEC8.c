#include "common.h"

u16 *func_8000A7D8();

/* func_8000AEC8 - name: teamMemberId(team, index)
 *
 * The first 16-bit value (+0, the id) of member index of team (func_8000A7D8, which gives the entry D_800459A0 for a
 * team or index out of range).
 *
 * Worth knowing:
 *   - Its C calls func_8000A7D8 with no arguments: team and index reach it unchanged in a0 and a1.
 */
u16 func_8000AEC8(void) {
    return *func_8000A7D8();
}
