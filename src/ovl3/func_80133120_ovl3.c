#include "common.h"

typedef struct Part {
    char pad0[0x4A];
    u16 unk4A;
    char pad4C[0x3C];
} Part;                                 /* 0x88 */

extern s16 D_80159A8C[];
extern s16 D_80159A92;
extern Part *D_80159A9C;

s32 func_80133120_ovl3(void) {
    D_80159A92 = 0;
    D_80159A9C[0].unk4A &= 0xFFF0;
    D_80159A9C[1].unk4A &= 0xFFF0;
    D_80159A9C[2].unk4A &= 0xFFF0;
    D_80159A9C[3].unk4A |= 1;
    D_80159A8C[0] = 0;
    return 0x13;
}
