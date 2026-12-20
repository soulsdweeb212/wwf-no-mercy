#include "common.h"

typedef struct S800A93C8 {
    char pad0[0x50];
    s32 unk50;
} S800A93C8;

#ifndef TARGET_PC /* on PC, the file reads D_800A9418, the variable at D_800A93C8 + 0x50, by its own name */
extern S800A93C8 D_800A93C8;
#else
extern s32 D_800A9418;
#endif
extern s32 D_800F295C;
extern s32 D_801056D0;
extern s16 D_801066D8;
extern u16 D_801066E0;
extern u16 D_80133C44;
extern u16 D_80133C80;

/* func_8010DDCC_ovl2 - name: updateShownText()
 *
 * Sets D_801066E0 (inferred: the text shown): when D_80133C44 & 0xF0 is 0x40, to D_80133C80 while overlay 1's dialog
 * answer D_800A9418 is -8 to 0, else to 0; otherwise to 0 once D_801066D8 reaches 0x808, or to D_80133C80 when
 * D_800F295C and the fade D_801056D0 are both 0 (else it is left as it was).
 */
void func_8010DDCC_ovl2(void) {
    if ((D_80133C44 & 0xF0) == 0x40) {
#ifdef TARGET_PC
        /* PC: the N64 reads the word at 0x800A9418 (D_800A93C8 + 0x50), the answer of overlay 1's dialog, which the
         * other files name D_800A9418: a variable of its own on the PC (group B's decision). */
        if (D_800A9418 >= -8 && D_800A9418 <= 0) {
#else
        if (D_800A93C8.unk50 >= -8 && D_800A93C8.unk50 <= 0) {
#endif
            D_801066E0 = D_80133C80;
        } else {
            D_801066E0 = 0;
        }
    } else if (D_801066D8 >= 0x808) {
        D_801066E0 = 0;
    } else if (D_800F295C == 0 && D_801056D0 == 0) {
        D_801066E0 = D_80133C80;
    }
}
