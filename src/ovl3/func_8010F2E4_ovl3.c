#include "common.h"

typedef struct {
    u8 pad0[0x104];
    s32 unk104;
} Game;

typedef struct {
    s32 unk0;
    u8 pad4[0x18];
} Row;

typedef struct {
    u8 pad0[0x2464];
    Row unk2464[4];
} S800A1974;

#ifndef TARGET_PC /* on PC, the words read through D_800A4020 are D_800A4038's (below) */
typedef struct {
    u8 pad0[0x14];
    s32 unk14[4];
} S800A4020;
#endif

extern Game D_800A9478;
extern s32 D_8015B810;
#ifdef TARGET_PC
/* PC: D_800A1974 ends at + 0x244C; the rows the N64 reads at + 0x2464 + 0x1C n are +0x18 of the rows of D_800A3DC0
 * (port_decls.h's EntrantRow, 0x1C bytes each). */
extern EntrantRow D_800A3DC0[4];
#else
extern S800A1974 D_800A1974;
#endif
extern u16 D_800BD4D0[];
#ifndef TARGET_PC /* on PC, D_800A4038 (below) */
extern S800A4020 D_800A4020;
#endif
extern s32 D_800A4038[];
s32 func_8000AAF4(s32, s32);

s32 func_8010F2E4_ovl3(void) {
    s32 r = 0;
    s32 id = -1;

    if (D_800A9478.unk104 & 0x200) {
        s32 n = D_8015B810 - 1;

        if (n >= 0 && n < 4) {
#ifdef TARGET_PC /* PC: +0x18 of row n of D_800A3DC0, as above */
            id = D_800BD4D0[D_800A3DC0[n].unk18];
#else
            id = D_800BD4D0[D_800A1974.unk2464[n].unk0];
#endif
        }
    } else if (D_800A9478.unk104 & 4) {
        s32 n = D_8015B810 & 3;

        if (n != 0) {
#ifdef TARGET_PC
            /* PC: the N64 reads the word at D_800A4020 + 0x14 + 4n (n is 1 to 3): D_800A4038[n - 1]. D_800A4020 is
             * the main program's message queue (0x18 bytes) and ends before it. */
            id = D_800A4038[n - 1];
#else
            id = D_800A4020.unk14[n];
#endif
        }
    } else if (D_800A9478.unk104 & 1) {
        if (D_8015B810 == 1) {
            id = D_800A4038[0];
        } else if (D_8015B810 == 2) {
            id = D_800A4038[1];
        }
    } else {
        if (D_8015B810 == 1) {
            id = D_800A4038[0];
        } else if (D_8015B810 == 2) {
            id = D_800A4038[2];
        }
    }
    if (id >= 0) {
        r = func_8000AAF4(id, 0);
        if (r < 0) {
            r = 0;
        }
    }
    return r;
}
