#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80003E90 */
extern s16 func_80003E90(s16);
#endif
extern s16 D_80062FE4;
extern u16 D_80062FE8;
extern u8 D_80043630[];
extern u8 D_80043638[];

s16 func_80003F84(void);

typedef struct { u8 p0[8]; u8 a[8]; s32 magic; u8 p1[4]; u8 b[8]; } H;
s32 func_80004368(H *h);

s32 func_8000401C(s32 *p) {
    s32 *q = p;
    s32 save = p[1];
    s32 x = -1;
    u32 i = 0;
    p[1] = 0;
    do {
        x ^= *q;
        i++;
        q++;
    } while (i < 0x20);
    p[1] = save;
    return x;
}
