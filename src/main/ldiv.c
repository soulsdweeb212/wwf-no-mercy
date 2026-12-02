#include "common.h"

/* Originally func_8003FC00 (its address name in decompdecomp's split assembly); the name ldiv comes from decompdecomp's symbol list. */

typedef struct { int quot; int rem; } divres;
int func_8003FBE0(void);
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
extern void func_8003FDF8();
extern void func_8003FEF4();
