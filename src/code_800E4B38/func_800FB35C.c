#include "common.h"

extern int D_8016B580[];
extern unsigned short D_80145924[];
struct S { unsigned short v; char pad[0xAE]; };
extern struct S D_80159744[];

void func_800FB35C(int i) {
    int r = -1;
    switch (D_8016B580[i]) {
    case 5: r = 0; break;
    case 6: r = 1; break;
    case 7: r = 2; break;
    case 8: r = 3; break;
    case 9: r = 4; break;
    case 10: r = 5; break;
    case 11: r = 6; break;
    case 12: r = 7; break;
    case 13: r = 8; break;
    case 14: r = 0x11; break;
    case 15: r = 0x12; break;
    case 16: r = 9; break;
    case 17: r = 10; break;
    case 18: r = 11; break;
    case 19: r = 12; break;
    case 20: r = 13; break;
    case 21: r = 14; break;
    case 22: r = 15; break;
    case 23: r = 16; break;
    case 24: r = 0x13; break;
    case 25: r = 0x14; break;
    case 26: r = 0x15; break;
    case 27: r = 0x16; break;
    case 28: r = 0x18; break;
    case 29: r = 0x19; break;
    case 30: case 31: case 32: case 0x116: r = 0x17; break;
    }
    if (r == -1) {
        D_80159744[i].v = 0;
    } else {
        D_80159744[i].v = D_80145924[r];
    }
}
