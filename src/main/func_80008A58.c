#include "common.h"

extern u8 D_80069660;

s32 func_80008A58(u8 c) {
    switch (c) {
    case 'R': case 'r': return 0xA;
    case 'G': case 'g': return 0xC;
    case 'B': case 'b': return 0xD;
    case 'K': case 'k': return 1;
    case 'P': case 'p': return 6;
    case 'O': case 'o': return 9;
    case 'C': case 'c': return 7;
    case 'W': case 'w': return 0xF;
    case 'H': case 'h':
        if (D_80069660 == 0xF) return 0xB;
        return D_80069660;
    case 'Y': case 'y':
        return 0xB;
    default: return D_80069660;
    }
}
