#include "common.h"

typedef struct {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
} S80003BD0;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80003BD0 and func_80003C94 */
void func_80003BD0(S80003BD0 *, s32);
void func_80003C94(S80003BD0 *, s32, void *);
#endif
extern s16 D_80103860;
extern u8 D_80103870[];

/* func_800D9CC0_ovl1 - name: loadUnlockTable(id)
 *
 * Loads the resource id into the buffer D_80103870 (func_80003C94), unless it is the one loaded already (D_80103860)
 * or bigger than 0x400 bytes unpacked (its descriptor's +0x08, func_80003BD0); keeps id in D_80103860 when it loads.
 */
#ifdef TARGET_PC
/* PC: the resource descriptor is port.h's ResDesc, and func_80003C94 returns it (the N64 passes sp20's address for
 * it); this function does not look at it. */
void func_800D9CC0_ovl1(s16 arg0) {
    ResDesc found;
    u16 id;

    if (arg0 != D_80103860) {
        id = arg0;
        func_80003BD0(&found, id);
        if (found.size < 0x401) {
            func_80003C94(id, D_80103870);
            D_80103860 = arg0;
        }
    }
}
#else
void func_800D9CC0_ovl1(s16 arg0) {
    S80003BD0 sp10;
    S80003BD0 sp20;
    u16 id;

    if (arg0 != D_80103860) {
        id = arg0;
        func_80003BD0(&sp10, id);
        if (sp10.c < 0x401) {
            func_80003C94(&sp20, id, D_80103870);
            D_80103860 = arg0;
        }
    }
}
#endif
