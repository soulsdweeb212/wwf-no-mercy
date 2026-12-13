#include "common.h"

typedef struct Man {
    char pad0[0x88];
    u16 unk88;
} Man;

extern Man *D_8016B8E8;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800FCEB4 */
void func_800FCEB4();
#endif

void func_800FCF44(void) {
    func_800FCEB4();
    D_8016B8E8->unk88 |= 1;
}
