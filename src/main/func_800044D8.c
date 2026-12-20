#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80003E90 */
extern s16 func_80003E90(s16);
#endif
#ifdef TARGET_PC
/* PC: libultra's osFlashSectorErase(pageNum), with the type of the game's definition (src/main/func_80030220.c: an
 * s32; libultra says u32, the same bits for every page passed); the port replaces it (pc_rules.md 3.15). */
s32 func_80030220(s32 pageNum);
#else
extern s32 func_80030220(s16);
#endif
extern s16 D_80062FE4;
extern u16 D_80062FE8;
extern u8 D_80043630[];
extern u8 D_80043638[];

s32 func_8000401C(s32 *p);

s16 func_80003F84(void);

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80004368 (it takes a FlashHeader *) */
typedef struct { u8 p0[8]; u8 a[8]; s32 magic; u8 p1[4]; u8 b[8]; } H;
s32 func_80004368(H *h);
#endif

/* func_800044D8 - name: flashEraseSector(page)
 *
 * Erases the sector that holds page `page` (osFlashSectorErase), up to four tries. Returns the last try's result:
 * 0 when it worked.
 */
s32 func_800044D8(s16 a) {
    s16 i = 0;
    s32 r;
    do {
        r = func_80030220(a);
        if (r == 0) break;
        i++;
    } while (i < 4);
    return r;
}
