#include "common.h"

char *func_80007F94(char *, char *);
char *func_800096D0(char *, s32, s32);

/* func_80112EB4_ovl3 - name: writeCountJp(out, n)
 *
 * Writes the count n at out with Japanese marks: for 1 the word "\x8f\x89", else "\x91\xe6", n as digits; then
 * "\x91\xe3" (inferred: "first" or "the n-th time"). Returns the end.
 */
char *func_80112EB4_ovl3(char *out, s32 n) {
    char *p;

    if (n == 1) {
        p = func_80007F94(out, "\x8f\x89");
    } else {
        p = func_800096D0(func_80007F94(out, "\x91\xe6"), n, 0);
    }
    return func_80007F94(p, "\x91\xe3");
}
