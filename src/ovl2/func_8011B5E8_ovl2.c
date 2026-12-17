#include "common.h"

typedef struct {
    u8 pad0[0x18];
    u8 unk18;
    u8 pad19[0x147];
    s16 unk160;
    s16 unk162;
    s16 unk164;
    s16 unk166;
    u8 pad168[0xC];
    s32 unk174;
} Slot;

extern Slot D_8014B730[32];

/* func_8011B5E8_ovl2 - name: clearSceneQuads()
 *
 * Marks the 32 quads of D_8014B730 free and hidden.
 */
void func_8011B5E8_ovl2(void) {
    Slot *p;
    s32 i;

    for (i = 0, p = D_8014B730; i < 32; i++, p++) {
        p->unk160 = -1;
        p->unk174 = 0;
        p->unk162 = 0;
        p->unk18 |= 0x80;
        p->unk166 = 0;
    }
}
