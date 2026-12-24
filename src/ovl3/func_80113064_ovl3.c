#include "common.h"

typedef struct {
    u8 pad0[0x104];
    s32 unk104;
} Save;

char *func_80007F94(char *, char *);
char *func_800096D0(char *, s32, s32);
extern Save D_800A9478;

/* func_80113064_ovl3 - name: writeNumberWord(out, n)
 *
 * Writes (n & 0xFF) + 1 as digits at out, then one of two Japanese words chosen by bit 1 of the rule flags (D_800A9478
 * +0x104) (inferred: "team" or "people"). Returns the end.
 *
 * Terms:
 *   rule flags  the s32 at D_800A9478 + 0x104; bit 1 (2) is read as two slots a side, a team match (inferred).
 */
char *func_80113064_ovl3(char *p, s32 arg1) {
    p = func_800096D0(p, (arg1 & 0xFF) + 1, 0);
    if (D_800A9478.unk104 & 2) {
        p = func_80007F94(p, "\x83\x60\x81\x5b\x83\x80\x96\xda");
    } else {
        p = func_80007F94(p, "\x90\x6c\x96\xda");
    }
    return p;
}
