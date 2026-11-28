#include "common.h"

extern u8 D_80069660;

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
        if (D_80069660 == 0xF) return 0xB;
        return D_80069660;
    case 'Y':
        return 0xB;
    case 'y':
    default: return D_80069660;
    }
}
