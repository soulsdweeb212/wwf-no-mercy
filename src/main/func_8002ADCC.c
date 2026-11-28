#include "common.h"

typedef struct { s32 a; s32 b; } P2;
extern P2 *D_80053124[];

s32 func_8002ADCC(void) {
    s32 m = 0;
    s32 v;
    P2 **p = D_80053124;
    if (*p != 0) {
        P2 **q = p;
        while (*q != 0) {
            v = (*q)->b;
            if (m < v) m = v;
            q++;
        }
    }
    return m;
}
