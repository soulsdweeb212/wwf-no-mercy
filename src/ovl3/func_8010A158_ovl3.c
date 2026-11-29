#include "common.h"

typedef struct { u16 y; u8 p[0x136]; } S;
extern S D_80158364[];
extern u16 D_800457A4, D_800457A6, D_800457A8;

void func_8010A158_ovl3(void) {
    s16 a = D_800457A4;
    D_800457A6 = a;
    D_800457A8 = D_80158364[a].y;
}
