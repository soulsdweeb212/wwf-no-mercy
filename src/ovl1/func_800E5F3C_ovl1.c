#include "common.h"

typedef struct Ent318 {
    char pad0[0x2F8];
    s16 unk2F8;
    char pad2FA[0x1E];
} Ent318;                               /* 0x318 */

extern Ent318 *D_80106128;

s16 func_800E5F3C_ovl1(s32 arg0) {
    return D_80106128[arg0].unk2F8;
}
