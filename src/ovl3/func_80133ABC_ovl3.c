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
s32 func_801091F0_ovl3(void);
s32 func_80133270_ovl3(u8 *);

/* func_80133ABC_ovl3 - name: fieldsChanged()
 *
 * 0 in game modes 0 and 1, else func_80133270_ovl3 of the fields (D_80091CA0 + 8); sets or clears bit 2 of
 * D_80159D0C's +0x6AA by the answer, and returns it.
 *
 * Terms:
 *   game mode  func_801091F0_ovl3's answer, the s8 at +0x100 of the match settings D_800A9478.
 */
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
