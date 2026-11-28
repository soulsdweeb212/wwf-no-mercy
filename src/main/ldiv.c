#include "common.h"

typedef struct { int quot; int rem; } divres;
int func_8003FBE0(void) {
    return (*(volatile int *)0xA4800018 & 3) != 0;
}
divres ldiv(int a, int b) {
    divres r;
    r.quot = a / b;
    r.rem = a - b * r.quot;
    if (r.quot < 0 && r.rem > 0) {
        r.quot++;
        r.rem -= b;
    }
    return r;
}
unsigned long long func_8003FDC4(unsigned long long a, unsigned long long b) {
    return a * b;
}
extern void func_8003FDF8();
extern void func_8003FEF4();
void __udivdi3(int a, int b, int c) {
    if (c == 0) {
        func_8003FEF4();
        return;
    }
    func_8003FDF8();
}
