#include "common.h"

typedef struct {
    u8 unk0;
    u8 pad1[4];
} Unk800F6B6C;

s32 func_80008350(u8, s32, s32 *);
extern Unk800F6B6C D_800F6B6C[];

/* func_800E7948_ovl1 - name: packedMoveValue(packed, index)
 *
 * Value index of packMoveValues' bit stream, without its top three bits: skips the fields before it. 0 for an index
 * of 0xB0 or more.
 */
s32 func_800E7948_ovl1(s32 arg0, s32 arg1) {
    s32 sp10 = 0;
    s32 i;

    for (i = 0; i < 0xB0; i++) {
        if (i == arg1) {
            return func_80008350(D_800F6B6C[i].unk0, arg0, &sp10);
        }
        sp10 = sp10 + D_800F6B6C[i].unk0 + 3;
    }
    return 0;
}
