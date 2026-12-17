#include "common.h"

u32 func_8000A6DC();
u32 func_8000A758(s32);

/* func_8000ADFC - name: teamOfWrestler(code)
 *
 * Which of the 12 teams of D_800A9990 has the wrestler as a member: the team's number (bits 8 to 15 of the search's
 * answer), or 0xFF when none has him. With bit 0x1000 of code set it looks for the id code & 0xFFF from the last team
 * back (func_8000A758); otherwise for code itself from the first team on (func_8000A6DC).
 *
 * Terms:
 *   team   one of the 12 records of D_800A9990: up to 9 members of 4 bytes (+0 an id, +2 a number) and their count at
 *          +0x24 (inferred: tag teams and stables).
 *
 * Worth knowing:
 *   - Its C calls func_8000A6DC with no argument: code reaches it unchanged in a0. Both searches give
 *     team << 8 | member, or -1.
 */
s32 func_8000ADFC(s32 arg0) {
    u32 val;

    if (arg0 & 0x1000) {
        val = func_8000A758(arg0 & 0xFFF) >> 8;
    } else {
        val = func_8000A6DC() >> 8;
    }
    return val & 0xFF;
}
