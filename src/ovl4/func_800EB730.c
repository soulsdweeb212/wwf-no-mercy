#include "common.h"

typedef struct Man {
    char pad0[0x88];
    u16 unk88;
} Man;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB704 */
void func_800EB704();
#endif

void func_800EB730(Man *man) {
    func_800EB704();
    man->unk88 |= 1;
}
