#include "common.h"

typedef struct Ent318 {
    char pad0[0x308];
    s32 unk308;
    char pad30C[0xC];
} Ent318;                               /* 0x318 */

extern Ent318 *D_80106128;

s32 func_800E6E2C_ovl1(s32 arg0) {
    return D_80106128[arg0].unk308 & 0x80;
}
