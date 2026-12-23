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
