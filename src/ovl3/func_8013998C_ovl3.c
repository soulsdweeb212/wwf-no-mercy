#include "common.h"

typedef struct {
    u8 pad0[0x2458];
    u8 unk2458;
    u8 unk2459;
    u8 unk245A;
    u8 pad245B[7];
    u8 unk2462;
} S800A1974;

#ifdef TARGET_PC
/* PC: +0x2458 to +0x2462 of D_800A1974 (0x244C bytes) lie in the first row of D_800A3DC0, a variable of its own: this
 * view of that row names the bytes by their offsets in it. */
typedef struct {
    u8 pad0[0xC];
    u8 unkC;    /* N64 +0x0C: D_800A1974 +0x2458 */
    u8 unkD;    /* +0x0D */
    u8 unkE;    /* +0x0E */
    u8 padF[7];
    u8 unk16;   /* +0x16: D_800A1974 +0x2462 */
} S800A3DC0;
extern S800A3DC0 D_800A3DC0;
#else
extern S800A1974 D_800A1974;
#endif

s32 func_8013998C_ovl3(void) {
#ifdef TARGET_PC
    /* PC: the bytes of D_800A3DC0's first row (see above). */
    s32 n = D_800A3DC0.unk16;
#else
    s32 n = D_800A1974.unk2462;
#endif
    s32 r = ((n * (n + 1)) >> 1) * 10;

    if (n >= 50) {
        r += 5000;
    }
    if (n >= 70) {
        r += 8000;
    }
    if (n == 100) {
        r += 1000000;
    }
#ifdef TARGET_PC
    /* PC: as above. */
    r += D_800A3DC0.unkC * 300;
    r += D_800A3DC0.unkD * 200;
    r += D_800A3DC0.unkE * 200;
#else
    r += D_800A1974.unk2458 * 300;
    r += D_800A1974.unk2459 * 200;
    r += D_800A1974.unk245A * 200;
#endif
    return r;
}
