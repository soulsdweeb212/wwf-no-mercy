#include "common.h"

typedef struct Man {
    char pad0[0x88];
    u16 unk88;
} Man;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB5E0 */
void func_800EB5E0();
#endif

#ifdef TARGET_PC
/* PC: every caller passes a second argument, which the N64 function does not name: it stays in a1, which nothing
 * writes before the jal, and func_800EB5E0 stores it at +0x14. The PC takes it and passes it on. */
void func_800EB6D4(void *arg0, s32 arg1) {
    Man *man = arg0;
    func_800EB5E0(arg0, arg1);
    man->unk88 |= 1;
}
#else
void func_800EB6D4(Man *man) {
    func_800EB5E0();
    man->unk88 |= 1;
}
#endif
