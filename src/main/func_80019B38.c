#include "common.h"

#ifdef TARGET_PC
/* PC: port_decls.h declares D_800A4050; its records are port.h's ModelPart. */
#else
typedef struct { u8 b[0x34]; } Ent34;
extern Ent34 D_800A4050[][28];
#endif
extern s16 D_8004912C[];
extern s8 D_8004FCFC[];
void func_8000CAF8(void *, s16, s16, s32, s32, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80019550 */
void func_80019550(s16, s16 *, s8, s32);
#endif

void func_80019B38(s16 arg0, s16 *arg1, s8 *arg2, s32 arg3) {
    u8 c;

    c = *arg2;
    if (*arg2 != 0) {
        do {
            if (*arg1 != 0 && D_8004FCFC[(s8)c] == 8) {
                func_8000CAF8(&D_800A4050[arg0][(s8)c], *arg1, D_8004912C[arg3], 0x80, 0x20, 0, 0);
                func_80019550(arg0, arg1, *arg2, 0x80);
            }
            arg2++;
            c = *arg2;
            arg1 += 2;
        } while (*arg2 != 0);
    }
}
