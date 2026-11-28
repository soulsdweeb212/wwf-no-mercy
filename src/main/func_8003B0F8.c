#include "common.h"

extern int func_80036600(unsigned char *, unsigned char *, int);
extern int __osPfsSelectBank(int *, int);
extern int __osContRamRead(int, int, int, unsigned char *);
extern int __osContRamWrite(int, int, int, unsigned char *, int);

int func_8003B0F8(int *arg0) {
    unsigned char a[32];
    unsigned char b[32];
    unsigned char c[32];
    int r;
    int i;
    if ((r = __osPfsSelectBank(arg0, 0)) != 0) return r;
    if ((r = __osContRamRead(arg0[1], arg0[2], 0, c)) != 0) return r;
    for (i = 31; i >= 0; i--) {
        a[i] = i;
    }
    if ((r = __osContRamWrite(arg0[1], arg0[2], 0, a, 0)) != 0) return r;
    if ((r = __osContRamRead(arg0[1], arg0[2], 0, b)) != 0) return r;
    if (func_80036600(a, b, 0x20) != 0) return 0xB;
    return __osContRamWrite(arg0[1], arg0[2], 0, c, 0);
}
