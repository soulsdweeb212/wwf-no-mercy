#include "common.h"

typedef struct Ent318 {
    char pad0[0x2FC];
    s16 unk2FC;
    char pad2FE[0x1A];
} Ent318;                               /* 0x318 */

extern s32 D_800F6364;
extern Ent318 *D_80106128;

void func_800E6AB8_ovl1(s32);

void func_8010FCB4_ovl2(s32 arg0) {
    Ent318 *ent;

    ent = &D_80106128[arg0];
    do {
        D_800F6364 = 0;
        func_800E6AB8_ovl1(arg0);
    } while (ent->unk2FC != 0);
}
