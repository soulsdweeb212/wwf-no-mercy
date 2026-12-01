#include "common.h"

typedef struct {
    u8 pad0[0x104];
    s32 unk104;
    u8 pad108[0xA];
    s16 unk112;
} Game;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} Row;

extern Game D_800A9478;

/* n is never set: the ROM reads an uninitialised register */
void func_801456FC_ovl3(u16 *arg0, Row *arg1) {
    s32 i;
    s32 j;
    s32 n;

    for (i = 0; i < D_800A9478.unk112; i++, arg1++) {
        arg1->unk8 = 0;
        for (j = 0; j < D_800A9478.unk112; j++) {
            if (n >= 0) {
                if ((arg1->unk0 < j && arg0[n] == 1) || (j < arg1->unk0 && arg0[n] == 2)) {
                    arg1->unk8 += 2;
                } else if (arg0[n] == 3) {
                    arg1->unk8++;
                }
            }
        }
    }
}
