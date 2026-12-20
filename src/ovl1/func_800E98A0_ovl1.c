#include "common.h"

#ifdef TARGET_PC
/* PC: D_800A84F0 + 0x23C is the variable D_800A872C, which many files name; on the PC D_800A84F0 is another one. */
extern s32 D_800A872C;
#else
typedef struct S800A84F0 {
    char pad0[0x23C];
    s32 unk23C;
} S800A84F0;

extern S800A84F0 D_800A84F0;
#endif
extern s32 D_80104C04;

void func_800E49B0_ovl1(void);
void func_800E883C_ovl1(u32);
s32 func_800E88AC_ovl1(s32, s32);

/* func_800E98A0_ovl1 - name: askMakeNewSave()
 *
 * Draws the fixed texts of screen 0x10 (drawScreenTexts, func_800E883C_ovl1), sets D_80104C04 to 1 and asks the
 * yes/no question 0xF5C2 on row 7 (askYesNo, func_800E88AC_ovl1). On the first answer (1) it makes a new save
 * (makeNewSave, func_800E49B0_ovl1); on either answer it then sets the screen number D_800A872C to 0x52. While no
 * answer is given it does nothing more (inferred: it is called again each frame).
 *
 * Worth knowing:
 *   - Case 1 falls through into case -1 on purpose (the assembly has no jump between them).
 *   - What the question says is not shown here; the name follows from what the yes answer does (inferred).
 */
void func_800E98A0_ovl1(void) {
    s32 answer;

    func_800E883C_ovl1(0x10);
    D_80104C04 = 1;
    answer = func_800E88AC_ovl1(0xF5C2, 7);
    switch (answer) {
    case 1:
        func_800E49B0_ovl1();
    case -1:
#ifdef TARGET_PC
        /* PC: D_800A872C, as above. */
        D_800A872C = 0x52;
#else
        D_800A84F0.unk23C = 0x52;
#endif
        break;
    }
}
