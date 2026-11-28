#include "common.h"

typedef struct { int pad0; int f4; int f8; u8 pad[0x59]; u8 f65; } S;
int __osPfsSelectBank(void *, int);
int __osContRamRead(int, int, u16, u16 *);
int __osContRamWrite(int, int, u16, u16 *, int);

int func_8003B814(S *arg0, u16 *arg1) {
    u16 tbl[4];
    u16 cs[2];
    u16 *p, *e;
    int i, j, r;
    u16 t;
    if (arg0->f65 != 0) {
        r = __osPfsSelectBank(arg0, 0);
        if (r != 0) return r;
    }
    tbl[0] = 1; tbl[1] = 3; tbl[2] = 4; tbl[3] = 6;
    i = 1;
    do {
        r = __osContRamRead(arg0->f4, arg0->f8, tbl[i], arg1);
        if (r != 0) return r;
        cs[1] = 0;
        cs[0] = 0;
        p = arg1;
        e = arg1 + 14;
        do {
            t = *p;
            p++;
            cs[0] += t;
            cs[1] += ~t;
        } while (p < e);
        if (arg1[14] == cs[0] && arg1[15] == cs[1]) break;
        i++;
    } while (i < 4);
    if (i == 4) return 10;
    for (j = 0; j < 4; j++) {
        if (j != i) {
            r = __osContRamWrite(arg0->f4, arg0->f8, tbl[j], arg1, 1);
            if (r != 0) return r;
        }
    }
    return 0;
}
