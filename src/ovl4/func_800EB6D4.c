#include "common.h"

typedef struct Man {
    char pad0[0x88];
    u16 unk88;
} Man;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB5E0 */
void func_800EB5E0();
#endif

void func_800EB6D4(Man *man) {
    func_800EB5E0();
    man->unk88 |= 1;
}
