#include "common.h"

extern u8 D_80085D21[];
extern u8 D_80052CC4[];
extern u8 D_80052CCC[];
extern u8 D_80052CD4[];

s32 func_80023A20(s16 a) {
    u32 i = D_80085D21[a * 0x608];
    u32 r, g, b, v;
    if (i == 6) {
        i = 5;
    }
    r = D_80052CC4[i] >> 1;
    if (r != 0) r += 0x40;
    g = D_80052CCC[i] >> 1;
    if (g != 0) g += 0x40;
    b = D_80052CD4[i] >> 1;
    if (b != 0) b += 0x40;
    v = (r & 0xF8) << 8;
    v |= 1;
    v |= (g & 0xF8) << 3;
    v |= (b & 0xF8) >> 2;
    return v;
}
