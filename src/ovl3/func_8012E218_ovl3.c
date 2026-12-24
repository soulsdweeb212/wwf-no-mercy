#include "common.h"

typedef struct {
    u8 pad0[3];
    u8 unk3;
    u8 pad4[8];
} Slot;

typedef struct {
    u8 pad0[0x128];
    Slot unk128[50];
} Game;

extern Game D_800A9478;
#ifdef TARGET_PC
/* PC: D_8014FA0E is the byte +2 of each 6-byte row of the table D_8014FA0C, the one variable there (pc_rules 3.8): its
 * rows start 2 bytes before D_8014FA0E's (the ROM's rows are a count, a text id and four slots, from 0x8014FA0C). */
extern u8 D_8014FA0C[][6];
#define D_8014FA0E ((u8 (*)[6])&D_8014FA0C[0][2])
#else
extern u8 D_8014FA0E[][6];
#endif

/* func_8012E218_ovl3 - name: setSlotTeams(row)
 *
 * Copies the first four bytes of row row of D_8014FA0E (6 bytes a row) to byte +3 of match slots 0 to 3 and clears
 * that byte in slots 4 to 49.
 *
 * Terms:
 *   match slots  the 50 rows of 0xC bytes at D_800A9478 + 0x128: +0x0 a wrestler, +0x2 his costume in the low two bits,
 *                +0x3 a team or side byte (inferred).
 */
void func_8012E218_ovl3(u8 arg0) {
    s32 i;
    u8 *p = D_8014FA0E[arg0];

    for (i = 0; i < 50; i++) {
        if (i < 4) {
            D_800A9478.unk128[i].unk3 = p[i];
        } else {
            D_800A9478.unk128[i].unk3 = 0;
        }
    }
}
