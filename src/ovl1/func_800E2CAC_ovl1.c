#include "common.h"

#ifdef TARGET_PC
/* PC: the options at +0x12 to +0x14 lie in D_800A946E, which the main program's files name as a variable of its own,
 * so on the PC this view of D_800A945C ends before it and the code reaches them through D_800A946E (docs/port.md,
 * "Names inside other objects"). */
typedef struct {
    u8 pad0[0xC];
    u8 unkC;
    u8 unkD;
    u8 unkE;
    u8 unkF;
    u8 unk10;
    u8 unk11;
} S800A945C;
extern u8 D_800A946E[3];
#else
typedef struct {
    u8 pad0[0xC];
    u8 unkC;
    u8 unkD;
    u8 unkE;
    u8 unkF;
    u8 unk10;
    u8 unk11;
    u8 unk12;
    u8 unk13;
    u8 unk14;
} S800A945C;
#endif

typedef struct {
    u8 pad0[4];
    u8 unk4[4][9];
} S800A875C;

void func_80004EE8(void);
extern S800A875C D_800A875C;
extern S800A945C D_800A945C;
extern u8 *D_800F6134;

/* func_800E2CAC_ovl1 - name: saveOptions()
 *
 * Packs the game's options and the four sets of rules into the save image and saves it (func_80004EE8): the nine
 * option bytes at D_800A945C + 0xC to + 0x14 into 18 bits at +0x6B58 (3, 1, 1, 1, 1, 3, 2, 4 and 2 bits, the lowest
 * first), and each set of eight rules of D_800A875C + 4 (9 bytes a set, 3 bits a rule) into 3 bytes from +0x6B5B on.
 *
 * Worth knowing:
 *   - The option byte at +0x12 is the one the main program reads as D_800A946E: func_800181F4 picks by it one of the
 *     four numbers of D_80048178 (0x60, 0x80, 0x90, 0). What that option sets is not known.
 */
void func_800E2CAC_ovl1(void) {
    u8 *p = D_800F6134;
    u32 x;
    s32 i;

#ifdef TARGET_PC
    /* PC: the options at +0x12 to +0x14 are D_800A946E's three bytes (see above). */
    x = (D_800A945C.unkC & 7) | ((D_800A945C.unkD & 1) << 3) | ((D_800A945C.unkE & 1) << 4) | ((D_800A945C.unkF & 1) << 5) |
        ((D_800A945C.unk10 & 1) << 6) | ((D_800A945C.unk11 & 7) << 7) | ((D_800A946E[0] & 3) << 10) |
        ((D_800A946E[1] & 0xF) << 12) | ((D_800A946E[2] & 3) << 16);
#else
    x = (D_800A945C.unkC & 7) | ((D_800A945C.unkD & 1) << 3) | ((D_800A945C.unkE & 1) << 4) | ((D_800A945C.unkF & 1) << 5) |
        ((D_800A945C.unk10 & 1) << 6) | ((D_800A945C.unk11 & 7) << 7) | ((D_800A945C.unk12 & 3) << 10) |
        ((D_800A945C.unk13 & 0xF) << 12) | ((D_800A945C.unk14 & 3) << 16);
#endif
    p[0x6B58] = x;
    p[0x6B59] = x >> 8;
    p[0x6B5A] = x >> 16;
    for (i = 0; i < 4; i++) {
        u8 *p = D_800F6134 + (i * 3 + 0x6B5B);
        u32 y = (D_800A875C.unk4[i][0] & 7) | ((D_800A875C.unk4[i][1] & 7) << 3) | ((D_800A875C.unk4[i][2] & 7) << 6) |
            ((D_800A875C.unk4[i][3] & 7) << 9) | ((D_800A875C.unk4[i][4] & 7) << 12) | ((D_800A875C.unk4[i][5] & 7) << 15) |
            ((D_800A875C.unk4[i][6] & 7) << 18) | ((D_800A875C.unk4[i][7] & 7) << 21);
        p[0] = y;
        p[1] = y >> 8;
        p[2] = y >> 16;
    }
    func_80004EE8();
}
