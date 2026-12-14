#include "common.h"

typedef struct Move { char unk0[0x24]; } Move;              /* 0x24 */
typedef struct Man {
    char pad0[0x304];
    u8 unk304;
    char pad305;
    u16 unk306;
    u16 unk308;
    u16 unk30A;
    u16 unk30C;
    u16 unk30E;
    SLOT_OF(Move) unk310;
    u8 unk314;
    char pad315;
    u16 unk316;
    u16 unk318;
    u16 unk31A;
    u16 unk31C;
    u16 unk31E;
    Move unk320;
} Man;

void bcopy(void *, void *, s32);

void func_800EC8EC(Man *man, Man *other) {
    other->unk314 = man->unk304;
    other->unk316 = man->unk306;
    other->unk318 = man->unk308;
    other->unk31A = man->unk30A;
    other->unk31C = man->unk30C;
    other->unk31E = man->unk30E;
    bcopy(SLOT_PTR(Move, man->unk310), &other->unk320, sizeof(Move));
}
