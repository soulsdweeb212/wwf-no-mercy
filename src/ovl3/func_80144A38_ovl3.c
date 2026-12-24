#include "common.h"

typedef struct {
    s16 unk0;
    u8 unk2;
    u8 unk3;
    u8 pad4[8];
} Slot;

typedef struct {
    u8 pad0[0x10C];
    s16 unk10C;
    s16 unk10E;
    u8 pad110[0x18];
    Slot unk128[50];
} Game;

extern u16 D_80104D08[5];
extern Game D_800A9478;
extern Slot D_801569A0[50];
extern s32 D_800BD948; /* = D_800BD930 + 0x18 */
extern s32 D_8015B80C;
s32 func_80137160_ovl3(s32);
s32 func_8000AE38(s32);
s32 func_8000ADFC(s32);
s32 func_80137318_ovl3(s32, s32);
Slot *func_8014056C_ovl3(void);
void bcopy(void *, void *, s32);

/* func_80144A38_ovl3 - name: startExhibitionWith(choice)
 *
 * Builds the match slots of D_800A9478 (+0x128) from the current slot and the other chosen wrestlers of D_80104D08,
 * keeps the old slots in D_801569A0, picks the arena (func_8000ADFC) and returns state 0x1A. (Name inferred.)
 *
 * Terms:
 *   match slots  the 50 rows of 0xC bytes at D_800A9478 + 0x128: +0x0 a wrestler, +0x2 his costume in the low two bits,
 *                +0x3 a team or side byte (inferred).
 */
s32 func_80144A38_ovl3(s32 arg0) {
    s32 id;
    s32 i;

    if (func_80137160_ovl3(D_80104D08[arg0]) != 0) {
        id = func_8000AE38(D_80104D08[arg0]);
    } else {
        id = 0;
    }
    bcopy(D_800A9478.unk128, D_801569A0, sizeof(D_801569A0));
    D_800A9478.unk128[0].unk0 = func_8014056C_ovl3()->unk0;
    D_800A9478.unk128[0].unk2 = func_8014056C_ovl3()->unk2;
    D_800BD948 = 1;
    for (i = 0; i < 5; i++) {
        if (i != arg0 && D_80104D08[i] != 0) {
            D_800A9478.unk128[D_800BD948].unk0 = func_8000AE38(D_80104D08[i]);
            D_800A9478.unk128[D_800BD948].unk2 = 0;
            D_800BD948++;
        }
    }
    if (id != 0) {
        D_800A9478.unk10E = func_8000ADFC(id);
        D_800A9478.unk10C = func_80137318_ovl3(D_800A9478.unk10E, id);
    } else {
        D_800A9478.unk10E = func_8000ADFC(D_800A9478.unk128[0].unk0);
        D_800A9478.unk10C = -1;
    }
    D_8015B80C = 0x80;
    return 0x1A;
}
