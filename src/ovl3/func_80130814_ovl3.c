#include "common.h"

typedef struct Game {
    char pad0[0x116];
    s16 unk116;
    s16 unk118;
} Game;

extern Game D_800A9478;
extern s16 D_80158F94;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_801091F0_ovl3 and func_8010AD2C_ovl3 */
s32 func_801091F0_ovl3();
s32 func_8010AD2C_ovl3(s16);
#endif
void func_8012EC60_ovl3(s32);

void func_80130814_ovl3(void) {
    if (func_801091F0_ovl3() == 0xF || func_8010AD2C_ovl3(D_800A9478.unk116) + func_8010AD2C_ovl3(D_800A9478.unk118) != 0) {
        func_8012EC60_ovl3(0x87);
        D_80158F94 = 0x14;
        return;
    }
    func_8012EC60_ovl3(0x86);
}
