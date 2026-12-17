#include "common.h"

typedef struct {
    u8 pad0[6];
    s16 unk6;
} Unk80104C50;

extern s16 D_80104C30;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80104C48 */
extern s32 D_80104C48;
#endif
extern Unk80104C50 D_80104C50[];
extern s16 D_80106158;
extern s16 D_8010660C;
extern s16 D_80106630;
extern s16 D_80106674;
extern s16 D_801066E0;

/* func_800F286C_ovl1 - name: resetRunScreen()
 *
 * Resets the state of the run screen's drawing: counters, D_80104C30, D_80106674, D_8010660C and D_80106630 to -1, the
 * font D_80104C48 to 0 (it is fetched again), and the 13 parts' fades.
 */
void func_800F286C_ovl1(void) {
    s32 i;

    D_80106158 = 0;
    D_801066E0 = 0;
    D_80104C30 = -1;
    D_80106674 = -1;
    D_80104C48 = 0;
    D_8010660C = -1;
    D_80106630 = -1;
    for (i = 12; i >= 0; i--) {
        D_80104C50[i].unk6 = 0;
    }
}
