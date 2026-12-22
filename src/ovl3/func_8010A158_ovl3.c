#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif

#ifndef TARGET_PC /* on PC, D_80158364 is +0x4 of screen 0 of D_80158360 (port_decls.h), reached by its screens below */
typedef struct { u16 y; u8 p[0x136]; } S;
extern S D_80158364[];
#endif
extern u16 D_800457A4, D_800457A6, D_800457A8;

void func_8010A158_ovl3(void) {
    s16 a = D_800457A4;
    D_800457A6 = a;
#ifdef TARGET_PC /* PC: the N64 steps from D_80158364 by the screens' 0x138 bytes: +0x4 of screen a, its chosen entry */
    D_800457A8 = D_80158360[a].unk4;
#else
    D_800457A8 = D_80158364[a].y;
#endif
}
