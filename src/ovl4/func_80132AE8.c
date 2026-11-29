#include "common.h"

typedef struct { u16 h[28]; } E38;
extern E38 D_80159518[];

void func_80132AE8(s32 n, u8 *out) {
    u16 *e = D_80159518[n].h;
    u16 *p;
    s32 i = 0;
    u8 t;
    *out = 0;
    if (e[20] & 0xC000) {
        p = e;
        for (; i < 8; i++, p++) {
            if (!(*p & 0xC000)) break;
        }
        if (i >= 8) {
            t = *out;
            *out = t | 1;
            if ((e[20] & 0xC000) == 0xC000) *out = t | 0x11;
            if (e[20] & 0x8000) *out |= 4;
            if (e[20] & 0x4000) *out |= 8;
            if (e[20] & 0xF00) *out |= 0x20;
        }
    } else {
        *out = 2;
        i = 1;
        e++;
        for (; i < 10; i++, e++) {
            if (*e & 0xC000) {
                if (*e & 0x8000) *out |= 4;
                if (*e & 0x4000) *out |= 8;
                if (*e & 0xF00) *out |= 0x20;
                break;
            }
        }
    }
}
