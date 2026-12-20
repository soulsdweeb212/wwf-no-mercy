#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80003E90 */
extern s16 func_80003E90(s16);
#endif
extern s16 D_80062FE4;
extern u16 D_80062FE8;
extern u8 D_80043630[];
extern u8 D_80043638[];

s16 func_80003F84(void);

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80004368 (it takes a FlashHeader *) */
typedef struct { u8 p0[8]; u8 a[8]; s32 magic; u8 p1[4]; u8 b[8]; } H;
s32 func_80004368(H *h);
#endif

/* func_8000401C - name: flashPageChecksum(page)
 *
 * The checksum of a page's 0x80 bytes: -1 XORed with its 32 words, word 1 (where the checksum itself is kept) taken
 * as 0 while it runs.
 */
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
