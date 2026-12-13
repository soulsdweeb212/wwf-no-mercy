#include "common.h"

/* identical to func_80028B5C in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
extern u8 D_80038E4C[];

/* Index into the 16-entry hex digit table. */
u8 *func_80028B48(s32 arg0);

/* func_80007F94: copies the string src to dst, its terminating NUL included, and returns the address of that NUL in
 * dst. Suggested name: stpcpy(dst, src).
 *
 *     *dst = *src;  if (*src == 0) return dst;  return func_80007F94(dst + 1, src + 1);
 *
 * The C calls itself; GCC turns the call into a jump back to the start, so it runs as a loop. func_80007FB8 uses it to
 * append: it finds the end of its first string and calls this with that end, its C passing no second argument, so
 * the source is its own second argument, still in a1. 23 functions call it, 11 of them in overlay 3 and 4 in
 * overlay 1. (The two comments at the end of this file, and the declaration above with its comment about a hex digit
 * table, describe no code of this file; no function of this game starts at the address that declaration names.) */
u8 *func_80007F94(u8 *arg0, u8 *arg1) {
    *arg0 = *arg1;
    if (*arg1 == 0) {
        return arg0;
    }
    return func_80007F94(arg0 + 1, arg1 + 1);
}

/* Append arg1 at the end of arg0. */

/* Copy arg1 to arg0, dropping tag markers ('<' '>' '{' '}') and their contents. */
