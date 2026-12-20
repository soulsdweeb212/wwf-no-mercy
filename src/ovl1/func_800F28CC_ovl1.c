#include "common.h"

#ifdef TARGET_PC
/* PC: the display-list cursor is a Gfx ** (pc_rules.md 3.12), as the three callees' definitions take it and the
 * caller func_801075DC_ovl2 passes it. The definitions return nothing, and func_800F2028_ovl1 takes the cursor alone
 * (the N64 also passes a 0 in a1, which it does not read). */
void func_800F00C0_ovl1(Gfx **);
void func_800F0748_ovl1(Gfx **);
void func_800F2028_ovl1(Gfx **);
#else
s32 func_800F00C0_ovl1(s32 *);
s32 func_800F0748_ovl1(s32 *);
s32 func_800F2028_ovl1(s32 *, s32);
#endif
extern s16 D_80106674;
extern u16 D_801066E0;

/* func_800F28CC_ovl1 - name: drawFrontEndOverlays(gfx)
 *
 * Adds overlay 1's screen elements to the frame's display list: the wipe of func_800F00C0_ovl1 while D_801066E0 is
 * set, the run's layout (func_800F2028_ovl1), and the picture elements of func_800F0748_ovl1 while D_80106674 is 0 or
 * more. func_801075DC_ovl2 calls it at the end of a frame.
 *
 * Worth knowing:
 *   - What each of the three draws is named after its own head comment; the grouping name is inferred.
 */
#ifdef TARGET_PC
/* PC: the cursor is a Gfx *, which the N64 keeps in an s32. */
void func_800F28CC_ovl1(Gfx **gfx) {
    Gfx *g;

    g = *gfx;
    if (D_801066E0 != 0) {
        func_800F00C0_ovl1(&g);
    }
    func_800F2028_ovl1(&g);
    if (D_80106674 >= 0) {
        func_800F0748_ovl1(&g);
    }
    *gfx = g;
}
#else
void func_800F28CC_ovl1(s32 *arg0) {
    s32 sp10;

    sp10 = *arg0;
    if (D_801066E0 != 0) {
        func_800F00C0_ovl1(&sp10);
    }
    func_800F2028_ovl1(&sp10, 0);
    if (D_80106674 >= 0) {
        func_800F0748_ovl1(&sp10);
    }
    *arg0 = sp10;
}
#endif
