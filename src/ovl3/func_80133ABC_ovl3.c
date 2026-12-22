#include "common.h"

typedef struct {
    u8 pad0[0x6AA];
    u16 unk6AA;
} Node;

typedef struct {
    u8 pad0[8];
    u8 unk8[9];
} Unk80091CA0;

extern Node *D_80159D0C;
extern Unk80091CA0 D_80091CA0;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801091F0_ovl3 */
s32 func_801091F0_ovl3(void);
#endif
s32 func_80133270_ovl3(u8 *);

s32 func_80133ABC_ovl3(void) {
    s32 n = func_801091F0_ovl3();
    s32 r;

    switch (n) {
    case 0:
    case 1:
        r = 0;
        break;
    default:
        r = func_80133270_ovl3(D_80091CA0.unk8);
        break;
    }
    if (r != 0) {
        D_80159D0C->unk6AA |= 4;
    } else {
        D_80159D0C->unk6AA &= ~4;
    }
    return r;
}
