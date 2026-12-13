#include "common.h"

typedef struct Man {
    char pad0[0x88];
    u16 unk88;
} Man;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB704 */
void func_800EB704();
#endif

#ifdef TARGET_PC
/* PC: every caller passes a second argument, which the N64 function does not name: it stays in a1, which neither this
 * function nor func_800EB704 writes before func_800EB5E0 reads it. The PC takes it and passes it on. */
void func_800EB730(void *arg0, s32 arg1) {
    Man *man = arg0;
    func_800EB704(arg0, arg1);
    man->unk88 |= 1;
}
#else
void func_800EB730(Man *man) {
    func_800EB704();
    man->unk88 |= 1;
}
#endif
