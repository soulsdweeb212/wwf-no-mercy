#include "common.h"

typedef struct Obj {
    char pad0[2];
    u16 unk2;
} Obj;

#ifdef TARGET_PC
/* PC: func_8000A7D8's definition takes two parameters and returns the address of a record of its own. */
void *func_8000A7D8(u32 a, s32 b);
#else
Obj *func_8000A7D8();
#endif

/* func_8000AEE8 - name: teamMemberNumber(team, index)
 *
 * The second 16-bit value (+2) of member index of team (func_8000A7D8); the same as func_8000AEC8 for the other half.
 *
 * Worth knowing:
 *   - Its C calls func_8000A7D8 with no arguments: team and index reach it unchanged in a0 and a1.
 */
#ifdef TARGET_PC
/* PC: the N64 function takes no parameters: its caller's a0 and a1 reach func_8000A7D8 unchanged (no instruction
 * before the jal writes them). The PC takes them and passes them on. */
u16 func_8000AEE8(u32 a, s32 b) {
    Obj *record = func_8000A7D8(a, b);

    return record->unk2;
}
#else
u16 func_8000AEE8(void) {
    return func_8000A7D8()->unk2;
}
#endif
