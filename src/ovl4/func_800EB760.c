#include "common.h"

typedef struct Man {
    char pad0[0x30];
    s32 unk30;
    s32 unk34;
    char pad38[0x50];
    u16 unk88;
} Man;

#ifdef TARGET_PC
void func_800EB760(void *arg0) {
    /* PC: port_decls.h declares the record void *, because each caller has a type of its own for it. */
    Man *man = arg0;

#else
void func_800EB760(Man *man) {
#endif
    man->unk30 = -1;
    man->unk34 = -1;
    man->unk88 &= 0xFFFB;
}
