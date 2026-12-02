#include "common.h"

extern void D_800DEDE0(int);
extern void func_800DCC9C();
extern void func_800DDAB4();
extern void func_800DFE38();
extern void func_800E0304();
extern void func_800E08C4();
extern int func_80131BA0();
extern int D_80097EC0;
extern unsigned char D_800A945C[];
extern unsigned short D_801532C0;
struct E { int *p; char pad[0xD8]; };
extern struct E D_801532F4[];
extern int *D_801555EC;
extern short D_801594DC;

void func_800DE58C(short arg0) {
    unsigned int i;
    int t;
    if (arg0 == 0) {
        func_800E0304();
        func_800DDAB4();
        t = D_80097EC0 & 0x02000000;
        *D_801555EC |= 0x80;
        if (t) {
            func_800DFE38();
            if (!(*D_801532F4[0].p & 0x80)) {
                for (i = 0; i < 5; i++) {
                    *D_801532F4[i].p |= 0x80;
                }
            }
            if (D_801532C0 & 0xC) {
                *D_801555EC &= ~0x80;
            }
        } else if (func_80131BA0() != 0) {
            func_800DFE38();
            if (!(D_80097EC0 & 0x02000000)) {
                if (D_801532C0 & 0xC) {
                    *D_801555EC &= ~0x80;
                }
            }
        } else if (D_800A945C[0xD] == 0 && D_801594DC != 0) {
            D_800DEDE0(0);
        } else {
            func_800DFE38();
        }
        func_800E08C4();
        func_800DCC9C();
        D_801532C0 += 1;
    }
}
