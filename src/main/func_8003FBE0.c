#include "common.h"

typedef struct { int quot; int rem; } divres;
int func_8003FBE0(void) {
    return (*(volatile int *)0xA4800018 & 3) != 0;
}
extern void func_8003FDF8();
extern void func_8003FEF4();
