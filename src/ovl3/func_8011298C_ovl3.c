#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80008184 (it takes two s32s) and func_80112920_ovl3 */
u8 *func_80008184(u8 *, s32);
s8 *func_80112920_ovl3(u8 *, u8 *, u8 *);
#endif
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
#ifdef TARGET_PC
    /* PC: func_80008184 keeps up to 40 entries under a pair of s32 numbers (+0x50 and +0x54 of an entry); this file
     * passes the addresses of the two names as that pair, which are never used as addresses there (the cache only
     * compares them and tests them for 0). So the PC passes each address's low 32 bits, as func_8010CBA0_ovl2 does
     * for one name: the names are those that func_8000A830 and func_8000A888 find, places in the same few objects,
     * so two of them do not share their low 32 bits (inferred, func_8010CBA0_ovl2 gives the reasons). */
    s32 nameKey = (s32)(uptr)s;
    s32 name2Key = (s32)(uptr)arg1;
    p = func_80008184(nameKey, name2Key);
#else
    p = func_80008184(s, (s32)arg1);
#endif
    if (p == NULL) {
        return D_801488B8;
    }
    if (*p == 0xFF) {
        func_80112920_ovl3(p, s, arg1);
    }
    return p;
}
