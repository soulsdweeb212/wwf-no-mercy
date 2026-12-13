#include "common.h"

typedef struct {
    char p0[0x14]; int f14; char p18[0x6A]; u16 h82; char p84[0x1A]; u16 h9E; short hA0;
} F;
typedef struct { char p0[0xC]; u16 c; } S;
extern int D_80097EC0;
extern char *D_80159618;
extern char *D_8016B8E8;
extern char *D_8016B92C;
extern char *D_8016B8EC;
extern char D_80159674[];
extern char D_8016B9C0[];
extern S *D_8015A6F0;
extern u16 D_8014D258[];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800FCEB4, func_8012E1E4 and func_8012EA74 */
extern float func_8012EA74();
extern int func_8012E1E4();
extern void func_800FCEB4();
#endif
extern double D_80150758, D_80150760;

void func_8010E26C(void) {
    int v;
    F *b;
    char *s0;
    switch (*(int *)(D_80159618 + 0x14)) {
    case 3:
    case 4:
    case 0xC:
        v = 0;
        if (D_80097EC0 & 0x1000) v = (short)(*(u16 *)(D_8016B8E8 + 0x9E) ^ 2);
        if (D_80097EC0 & 0x2000) v = *(short *)(D_8016B92C + 0x9E);
        b = (F *)(D_8016B8EC + v * 0x358);
        if (b->hA0 != -1 && (b->h82 & 1)) {
            s0 = (char *)b + 0x120;
            if (b->f14 == 0x50) {
                if (func_8012EA74(D_80159674, D_8016B9C0) < D_80150758) func_800FCEB4(1);
            } else if (func_8012EA74(D_80159674, s0) < D_80150760) {
                D_8015A6F0->c = D_8014D258[func_8012E1E4(D_80159674, s0)];
            }
        }
        return;
    default:
        func_800FCEB4(0);
    }
}
