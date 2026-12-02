#include "common.h"

typedef struct Man {
    char pad0[0x88];
    u16 unk88;
} Man;

void func_800EB5E0();

void func_800EB6D4(Man *man) {
    func_800EB5E0();
    man->unk88 |= 1;
}
