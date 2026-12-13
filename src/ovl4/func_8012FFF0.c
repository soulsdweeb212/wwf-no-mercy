#include "common.h"

typedef struct Man {
    char pad0[0xE2];
    u8 unkE2;
    char padE3[0x29];
    s32 unk10C;
    char pad110[0x1D8];
    s32 unk2E8;
    char pad2EC[3];
    u8 unk2EF;
} Man;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E13C */
s32 func_8012E13C(s32, s32);
#endif
void func_80130038(Man *);
s32 func_80130180(Man *);

#ifdef TARGET_PC
void func_8012FFF0(void *arg0) {
    /* PC: port_decls.h declares the record void *, because each caller has a type of its own for it. */
    Man *man = arg0;

#else
void func_8012FFF0(Man *man) {
#endif
    man->unkE2 = man->unk2EF;
    man->unk10C = func_8012E13C(man->unk10C, man->unk2E8);
    func_80130180(man);
    func_80130038(man);
}
