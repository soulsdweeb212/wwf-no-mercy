#include "common.h"

/* Originally func_8003FC84 (its address name in decompdecomp's split assembly); the name lldiv comes from decompdecomp's symbol list. */

typedef struct { long long quot; long long rem; } lldiv_t_;
extern long long func_8003FFC0(long long, long long);

lldiv_t_ lldiv(long long n, long long d) {
    lldiv_t_ r;
    r.quot = func_8003FFC0(n, d);
    r.rem = n - d * r.quot;
    if (r.quot < 0 && r.rem > 0) {
        r.quot++;
        r.rem -= d;
    }
    return r;
}
