#include "common.h"

extern int D_8016B580[];
extern unsigned short D_80145924[];
struct S { unsigned short v; char pad[0xAE]; };
#ifdef TARGET_PC
/* PC: D_80159744 is inside the records at D_801596C0. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through the records. */
extern u8 D_801596C0[];
#define D_80159744 ((struct S *)(D_801596C0 + 0x84))
#else
extern struct S D_80159744[];
#endif

void func_800FB35C(int i) {
    int r = -1;
    switch (D_8016B580[i]) {
    case 5: case 10: case 15: case 20: r = 0; break;
    case 25: case 30: case 35: case 40: case 45: case 50: case 55: case 60: case 65: r = 1; break;
    case 70: r = 2; break;
    case 73: case 74: case 75: case 76: r = 3; break;
    case 77: case 78: case 79: case 80: r = 4; break;
    case 81: r = 5; break;
    case 86: case 90: r = 6; break;
    case 88: case 92: r = 7; break;
    case 94: r = 8; break;
    case 104: r = 0x11; break;
    case 105: r = 0x12; break;
    case 108: case 113: r = 9; break;
    case 118: case 123: r = 10; break;
    case 128: r = 11; break;
    case 130: case 132: r = 12; break;
    case 134: case 136: r = 13; break;
    case 138: r = 14; break;
    case 186: case 188: case 190: r = 15; break;
    case 192: case 194: case 196: case 198: r = 16; break;
    case 200: case 202: r = 0x13; break;
    case 205: r = 0x14; break;
    case 256: r = 0x15; break;
    case 257: r = 0x16; break;
    case 273: r = 0x18; break;
    case 275: r = 0x19; break;
    case 278: r = 0x17; break;
    }
    if (r == -1) {
        D_80159744[i].v = 0;
    } else {
        D_80159744[i].v = D_80145924[r];
    }
}
