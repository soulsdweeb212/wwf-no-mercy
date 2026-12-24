#include "common.h"

typedef struct Row {
    char pad0[3];
    u8 unk3;
} Row;
typedef struct Game {
    char pad0[0x112];
    s16 unk112;
} Game;

extern Game D_800A9478;

Row *func_80130004_ovl3(s32, s32);

/* func_80130124_ovl3 - name: slotRowByte3(index)
 *
 * Byte +3 of findSlotRow(match settings +0x112, index) (func_80130004_ovl3).
 */
u8 func_80130124_ovl3(s32 arg0) {
    return func_80130004_ovl3(D_800A9478.unk112, arg0)->unk3;
}
