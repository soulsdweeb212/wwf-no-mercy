#include "common.h"

extern s32 func_8003D7E4();
extern s32 _Printf(s32 (*)(), s32, s32, void *);

s32 func_80036B28(s32 a, s32 b, s32 c) {
    func_8003D7E4();
    return a + c;
}

s32 func_80036AD0(char *buf, s32 b, s32 c, s32 d) {
    s32 r = _Printf(func_80036B28, (s32)buf, b, &c);
    if (r >= 0) {
        buf[r] = 0;
    }
    return r;
}

void bzero(char *p, s32 n) {
    s32 t;
    if (n >= 12) {
        s32 al = -(s32)p & 3;
        n -= al;
        if (al != 0) {
            *(s32 *)p = 0;
            p += al;
        }
        t = n & ~0x1F;
        n -= t;
        if (t != 0) {
            char *e = p + t;
            do {
                ((s32 *)p)[0] = 0;
                ((s32 *)p)[1] = 0;
                ((s32 *)p)[2] = 0;
                ((s32 *)p)[3] = 0;
                p += 0x20;
                ((s32 *)p)[-4] = 0;
                ((s32 *)p)[-3] = 0;
                ((s32 *)p)[-2] = 0;
                ((s32 *)p)[-1] = 0;
            } while (p != e);
        }
        t = n & ~3;
        n -= t;
        if (t != 0) {
            char *e = p + t;
            do {
                p += 4;
                ((s32 *)p)[-1] = 0;
            } while (p != e);
        }
    }
    if (n > 0) {
        char *e = p + n;
        do {
            p += 1;
            p[-1] = 0;
        } while (p != e);
    }
}

void func_80038820(s32 *m) {
    m[0] = 0x3F800000;
    m[1] = 0;
    m[2] = 0;
    m[3] = 0;
    m[4] = 0;
    m[5] = 0x3F800000;
    m[6] = 0;
    m[7] = 0;
    m[8] = 0;
    m[9] = 0;
    m[10] = 0x3F800000;
    m[11] = 0;
    m[12] = 0;
    m[13] = 0;
    m[14] = 0;
    m[15] = 0x3F800000;
}
