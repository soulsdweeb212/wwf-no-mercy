#include "common.h"

typedef struct Ent318 {
    char pad0[0x2F0];
    s16 unk2F0;
    char pad2F2[0x26];
} Ent318;                               /* 0x318 */

extern Ent318 *D_80106128;

void func_800E6E04_ovl1(s32 arg0, s16 arg1) {
    D_80106128[arg0].unk2F0 = arg1;
}
