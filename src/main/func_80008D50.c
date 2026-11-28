#include "common.h"

extern u8 D_80063560[];
extern u8 D_80069660;
extern s32 D_8004597C;
extern s32 D_800A8958[];
extern u16 D_800BD900[];

u8 *func_80008D50(s32 i) {
    return D_80063560 + i * 0xC0;
}

s32 func_80008A58(u8 c) {
    switch (c) {
    case 'B': return 0xD;
    case 'C': return 7;
    case 'G': return 0xC;
    case 'H':
        if (D_80069660 == 0xF) return 0xB;
        return D_80069660;
    case 'K': return 1;
    case 'O': return 9;
    case 'P': return 6;
    case 'R': return 0xA;
    case 'W': return 0xF;
    case 'Y': return 0xB;
    default: return D_80069660;
    }
}

s32 func_80008824(u8 *p) {
    switch (p[0]) {
    case 'P':
    case 'p':
        if (p[2] == '0') return D_800A8958[D_8004597C];
        return D_800A8958[(p[2] - '1') & 3];
    case 'C':
    case 'c':
        if (p[2] == '0') return (D_800BD900[0] >> 12) & 3;
        return (D_800BD900[(p[2] - '1') & 7] >> 12) & 3;
    }
    return 0;
}

typedef struct {
    u8 *str;
    u8 pad[0xE];
    u16 flags;
    u16 cnt;
    s32 sum;
} S8694;

void func_80008694(S8694 *s) {
    u8 *p = s->str;
    s->sum = 0;
    s->cnt = 0;
    if (!((u32)s->str & 0x40000000)) {
        while (*p != 0) {
            if ((s->flags & 1) && *p == 10) break;
            s->sum += *p << ((*p + s->cnt) & 0xF);
            p++;
            s->cnt++;
        }
    }
}
