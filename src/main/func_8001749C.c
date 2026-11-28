#include "common.h"

extern int func_8000367C(int, int, int, int, int);
extern void func_80027884(int, int);
extern int D_800484E4;
extern short D_800484F2;
extern int D_80076280[];
extern short D_800A8968;

void func_8001749C(void) {
    short s;
    unsigned int i;
    if (D_800A8968 < 0x14) {
        s = 0x80;
    } else {
        s = (-(D_800A8968 == 0x14) & 0x70) | 0x50;
    }
    if (D_800484E4 != 0) {
        if (s != D_800484F2) {
            func_80027884(D_800484E4, s);
            D_800484F2 = s;
        }
    }
    if (D_800484E4 == 0) {
        D_800484E4 = func_8000367C(0x57, s, 0x80, 1, -1);
        for (i = 0; i < 0xB5; i++) {
            D_80076280[i] = 0;
        }
    }
}
