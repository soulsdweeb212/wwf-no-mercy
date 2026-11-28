#include "common.h"

extern char D_800A4460[];
struct P { u8 f; char pad[0x26F]; };
extern struct P D_800A8BD4[];
extern u8 D_8009FF78[];
extern char D_800A9458[];
extern int D_801594D8;
extern int func_8000CAF8();
void func_8001A7B0(s16 arg0, s16 arg1)
{
    s32 s, t, new_var;
    if (D_801594D8 == 0) {
        switch (D_8009FF78[arg1]) {
        case 0: s = 0xE; t = 0xF; break;
        case 1: s = 0x10; t = 0x11; break;
        case 2: s = 0x12; t = 0x13; break;
        case 3: s = 0x14; t = 0x15; break;
        case 4: s = 0x16; t = 0x17; break;
        case 5: s = 0x18; t = 0x19; break;
        case 6:
        default: s = 0xC; t = 0xD; break;
        }
        func_8000CAF8(&D_800A4460[arg0 * 0x5B0], 0x1A, s, 0xC0, 0x20, 0, 0);
        do { new_var = 0x1B; func_8000CAF8(&D_800A4460[(arg0 * 0x5B0) - 0x374], new_var, t, 0xC0, 0x20, 0, 0); D_800A8BD4[arg0].f |= 0x20; } while (0);
        D_800A9458[arg0] = D_8009FF78[arg1];
    }
}
