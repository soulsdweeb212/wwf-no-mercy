#include "common.h"

s32 func_800EE064(void);
extern s32 D_80097EC0;
extern char D_801599A4[];
extern char D_80159A30[];
extern u8 D_8016B598;
extern u8 D_8016B599;
extern u16 D_8016B650;

s32 func_800ED9C4(void) {
    s32 i;
    s32 off;
    s32 v;
    s32 none;
    s32 be;
    if (D_8016B599 & 0x40) return 1;
    if (D_8016B598 & 2) return 1;
    if ((D_8016B650 & 0x800) && !(D_80097EC0 & 0x21000)) return 1;
    if (func_800EE064()) return 1;
    i = 0;
    none = -1;
    be = 0xBE;
    off = 0;
loop:
    if (*(s16 *)(D_80159A30 + off) != none) {
        v = *(s32 *)(D_801599A4 + off);
        do {
            if (v == 0xD0 || v == 0xD1) return 1;
        } while (0);
        if (v == be) return 1;
    }
    i++;
    off += 0x358;
    if (i < 4) goto loop;
    return 0;
}
