#include "common.h"

typedef struct {
    char p0[0x14]; int f14; char p18[0x6A]; u16 h82; char p84[0x12]; u16 h96; char p98[8]; short hA0; char pa2[0x47]; u8 fE9; char pea[7]; u8 fF1; char pf2[0x266];
} F;
extern F D_80159990[];
extern int D_80097EC0;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80138BE0 */
extern int func_80138BE0();
#endif

int func_801203D0(F *a) {
    int r, cnt, i, t;
    if (D_80097EC0 & 0xC000) return (a->fE9 & 0x14) != 0;
    cnt = 0;
    if (D_80097EC0 & 0x21000) {
        for (i = 0; i < 4; i++) {
            if (D_80159990[i].hA0 != -1) {
                if (D_80159990[i].fE9 & 0x10) {
                    t = D_80159990[i].h82 & 4;
                    cnt += t != 0;
                } else if (D_80159990[i].fE9 & 2) {
                    t = D_80159990[i].fF1 & 2;
                    cnt += t != 0;
                }
            }
        }
        if ((a->fE9 & 1) && (((a->h96 & 0xC0) != 0) | (cnt != 0))) return 1;
        if ((a->fE9 & 2) && ((a->fF1 & 2) || (((a->h96 & 0xC0) != 0) | (cnt != 0)))) return 1;
        if (a->fE9 & 0x14) return 1;
    }
    if (!(D_80097EC0 & 0x2000)) return 0;
    if (a->fE9 & 0x10) return 1;
    if (!(a->h82 & 4) || a->f14 == 3) {
#ifdef TARGET_PC /* on PC, the argument is passed: on the N64, a is still in a0 at the call */
        if (func_80138BE0((u8 *)a) == 0) return 0;
#else
        if (func_80138BE0() == 0) return 0;
#endif
    }
    return 1;
}
