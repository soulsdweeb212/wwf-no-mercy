#include "common.h"

u8 *func_8000B530(int, int);
void bcopy(void *, void *, int);

void func_8000BA58(int x) {
    int i;
    u8 *b;
    u8 *a;
    a = func_8000B530(x, 0);
    i = 1;
    b = a + 0x4E;
    do {
        bcopy(a, b, 0x15);
        bcopy(a + 0x15, b + 0x15, 0xB);
        bcopy(a + 0x20, b + 0x20, 0x11);
        i++;
        b += 0x4E;
    } while (i < 4);
}
