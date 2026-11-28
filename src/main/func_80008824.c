#include "common.h"

extern u8 D_80069660;
extern s32 D_8004597C;
extern s32 D_800A8958[];
extern u16 D_800BD900[];

s32 func_80008A58(u8 c) {
    switch (c) {
    case 'R': return 0xA;
    case 'G': return 0xC;
    case 'B': return 0xD;
    case 'K': return 1;
    case 'P': return 6;
    case 'O': return 9;
    case 'C': return 7;
    case 'W': return 0xF;
    case 'H':
        if (D_80069660 != 0xF) return D_80069660;
    case 'Y':
        return 0xB;
    case 'y':
    default: return D_80069660;
    }
}

s32 func_80008824(u8 *p) {
    s32 i;
    switch (p[0]) {
    case 'P':
    case 'p':
        if (p[2] == '0') i = D_8004597C;
        else i = (p[2] - '1') & 3;
        return D_800A8958[i];
    case 'C':
    case 'c':
        if (p[2] == '0') i = 0;
        else i = (p[2] - '1') & 7;
        return (D_800BD900[i] >> 12) & 3;
    }
    return 0;
}
