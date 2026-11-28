#include "common.h"

typedef struct { char pad[0xC]; s8 c; s8 d; s8 e; s8 f; } E10;
extern u16 D_80047EB0;
extern const f64 D_80055B50, D_80055B58, D_80055B60;

void func_8000C7EC(E10 *p, s16 n) {
    u16 i;
    int t, v;
    if (D_80047EB0 == 1) {
        for (i = 0; i < n; i++) {
            p->d = p->d * D_80055B50;
            t = p->e * D_80055B58;
            p->e = t;
            v = (p->c + p->d + (s8)t) * D_80055B60;
            p->c = v;
            p->d = v;
            p->e = (u8)p->c;
            p++;
        }
    }
}
