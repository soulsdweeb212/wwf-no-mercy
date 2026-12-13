#include "common.h"

typedef struct Man {
    char pad0[0x88];
    u16 unk88;
} Man;

extern Man *D_8016B8E8;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800FCEB4 */
void func_800FCEB4();
#endif

#ifdef TARGET_PC
/* PC: the N64 function names no parameter, but a0 still holds its caller's first argument when it calls func_800FCEB4,
 * which stores it. The PC takes it and passes it on. */
void func_800FCF44(s32 arg0) {
    func_800FCEB4(arg0);
    D_8016B8E8->unk88 |= 1;
}
#else
void func_800FCF44(void) {
    func_800FCEB4();
    D_8016B8E8->unk88 |= 1;
}
#endif
