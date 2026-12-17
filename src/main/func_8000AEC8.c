#include "common.h"

#ifdef TARGET_PC
/* PC: func_8000A7D8's definition takes two parameters and returns the address of a record of its own. */
void *func_8000A7D8(u32 a, s32 b);
#else
u16 *func_8000A7D8();
#endif

/* func_8000AEC8 - name: teamMemberId(team, index)
 *
 * The first 16-bit value (+0, the id) of member index of team (func_8000A7D8, which gives the entry D_800459A0 for a
 * team or index out of range).
 *
 * Worth knowing:
 *   - Its C calls func_8000A7D8 with no arguments: team and index reach it unchanged in a0 and a1.
 */
#ifdef TARGET_PC
/* PC: the N64 function takes no parameters: its caller's a0 and a1 reach func_8000A7D8 unchanged (no instruction
 * before the jal writes them). The PC takes them and passes them on. It reads the record's first u16. */
u16 func_8000AEC8(u32 a, s32 b) {
    u16 *record = func_8000A7D8(a, b);

    return *record;
}
#else
u16 func_8000AEC8(void) {
    return *func_8000A7D8();
}
#endif
