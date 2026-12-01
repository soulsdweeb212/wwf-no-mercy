#include "common.h"

typedef struct {
    u8 pad0[0x38];
} Rec;

typedef struct {
    u8 pad0[0x104];
    s32 unk104;
    u8 pad108[6];
    s16 unk10E;
    s16 unk110;
    s16 unk112;
    s16 unk114;
    s16 unk116;
    s16 unk118;
    s16 unk11A;
    s16 unk11C;
    s16 unk11E;
    s32 unk120;
    Rec *unk124;
} Game;

typedef struct {
    u8 pad0[0xC];
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    u8 pad14[0x124];
} Menu;

extern Game D_800A9478;
extern Menu D_80158360[];
extern Rec D_800A9990[];
extern s16 D_800457A4;
extern s32 D_80147F20;
s32 func_801371EC_ovl3(s32);
void func_80109324_ovl3(s32);

s32 func_8010958C_ovl3(s32 arg0) {
    s32 r = D_800457A4;

    D_800A9478.unk11E = 0;
    do {
        if (arg0 < 0) {
            D_800A9478.unk10E--;
            if (D_800A9478.unk10E < 0) {
                D_800A9478.unk10E = 0xB;
            }
        } else {
            D_800A9478.unk10E++;
            if (D_800A9478.unk10E >= 0xC) {
                D_800A9478.unk10E = 0;
            }
        }
    } while (func_801371EC_ovl3(D_800A9478.unk10E) == 0);
    D_800A9478.unk124 = &D_800A9990[D_800A9478.unk10E];
    if (arg0 == 1 || arg0 == -1) {
        D_800A9478.unk11A = arg0 * 0x60;
        r = (D_800457A4 == 0x1A) ? 0x1B : 0x1A;
        D_80158360[r].unkC = 0;
        D_80158360[D_800457A4].unkC = D_800A9478.unk11A;
        D_80158360[r].unkE = D_80158360[r].unk12 = D_80158360[D_800457A4].unkE = D_80158360[D_800457A4].unk12 = 0;
        func_80109324_ovl3(D_80147F20);
    }
    return r;
}
