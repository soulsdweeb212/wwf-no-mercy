#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif

typedef struct Game {
    char pad0[0x116];
    s16 unk116;
    s16 unk118;
} Game;

extern Game D_800A9478;
#ifdef TARGET_PC
/* PC: D_80158F94 is a place inside the screens D_80158360 (port_decls.h). */
#define D_80158F94 (D_80158360[10].unk4)
#else
extern s16 D_80158F94;
#endif

#ifndef TARGET_PC /* on PC, port_decls.h declares func_801091F0_ovl3 and func_8010AD2C_ovl3 */
s32 func_801091F0_ovl3();
s32 func_8010AD2C_ovl3(s16);
#endif
void func_8012EC60_ovl3(s32);

/* func_80130814_ovl3 - name: showPairButton()
 *
 * func_8012EC60_ovl3(0x87), and D_80158F94 = 0x14, in game mode 15 or when either of the two chosen slots (+0x116,
 * +0x118 of the match settings) has a team byte (func_8010AD2C_ovl3); otherwise func_8012EC60_ovl3(0x86).
 *
 * Terms:
 *   game mode  func_801091F0_ovl3's answer, the s8 at +0x100 of the match settings D_800A9478.
 */
void func_80130814_ovl3(void) {
    if (func_801091F0_ovl3() == 0xF || func_8010AD2C_ovl3(D_800A9478.unk116) + func_8010AD2C_ovl3(D_800A9478.unk118) != 0) {
        func_8012EC60_ovl3(0x87);
        D_80158F94 = 0x14;
        return;
    }
    func_8012EC60_ovl3(0x86);
}
