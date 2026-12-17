#include "common.h"

typedef struct Obj {
    char pad0[2];
    u16 unk2;
} Obj;

Obj *func_8000A7D8();

/* func_8000AEE8 - name: teamMemberNumber(team, index)
 *
 * The second 16-bit value (+2) of member index of team (func_8000A7D8); the same as func_8000AEC8 for the other half.
 *
 * Worth knowing:
 *   - Its C calls func_8000A7D8 with no arguments: team and index reach it unchanged in a0 and a1.
 */
u16 func_8000AEE8(void) {
    return func_8000A7D8()->unk2;
}
