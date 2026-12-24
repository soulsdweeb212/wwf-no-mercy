#include "common.h"

u8 *func_80008184(u8 *, s32);
s8 *func_80112920_ovl3(u8 *, u8 *, u8 *);
extern u8 D_801488B8[];

/* func_8011298C_ovl3 - name: pairName(name, name2)
 *
 * The text cache's copy of two names joined by func_80112920_ovl3 (name, then name2 between the marks D_80154A50 and
 * D_80154A54), kept under the two names' addresses. An empty name, or a full cache, gives the empty text D_801488B8.
 *
 * Terms:
 *   text cache  the main program's 40 entries of 0x58 bytes (func_80008184): a text kept under a pair of numbers; a new
 *               entry starts with the byte 0xFF, so its caller fills it once.
 *
 * Worth knowing:
 *   - The callers pass the two names of a team (func_8010AD64_ovl3, func_80115E0C_ovl3, func_8012073C_ovl3) (inferred).
 */
u8 *func_8011298C_ovl3(u8 *s, u8 *arg1) {
    u8 *p;

    if (*s == 0) {
        return D_801488B8;
    }
    p = func_80008184(s, (s32)arg1);
    if (p == NULL) {
        return D_801488B8;
    }
    if (*p == 0xFF) {
        func_80112920_ovl3(p, s, arg1);
    }
    return p;
}
