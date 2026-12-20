#include "common.h"

#ifdef TARGET_PC
/* PC: the five places are variables of their own, which many files name: the N64 C reaches each from the variable
 * before it (D_800A84F0 + 0x23C is D_800A872C, D_8009ED0C + 0xC D_8009ED18, D_800A93C8 + 0x50 D_800A9418, D_800A10CC +
 * 8 D_800A10D4, D_800A9358 + 0x6C D_800A93C4), which on the PC are other variables. */
extern s32 D_8009ED18;
extern s32 D_800A10D4;
extern s32 D_800A872C;
extern s32 D_800A93C4;
extern s32 D_800A9418;

void func_800E91A0_ovl1(s32 arg0, s32 arg1) {
    D_800A872C = 0x46;
    D_8009ED18 = 0;
    D_800A9418 = 0;
    D_800A10D4 = arg1;
    D_800A93C4 = arg0;
}
#else
typedef struct S800A84F0 {
    char pad0[0x23C];
    s32 unk23C;
} S800A84F0;
typedef struct S8009ED0C {
    char pad0[0xC];
    s32 unkC;
} S8009ED0C;
typedef struct S800A93C8 {
    char pad0[0x50];
    s32 unk50;
} S800A93C8;
typedef struct S800A10CC {
    char pad0[8];
    s32 unk8;
} S800A10CC;
typedef struct S800A9358 {
    char pad0[0x6C];
    s32 unk6C;
} S800A9358;

extern S8009ED0C D_8009ED0C;
extern S800A10CC D_800A10CC;
extern S800A84F0 D_800A84F0;
extern S800A9358 D_800A9358;
extern S800A93C8 D_800A93C8;

/* func_800E91A0_ovl1 - name: startScreen46(a, b)
 *
 * Sets five variables of the main program: the screen number D_800A872C to 0x46, the screen's frame counter
 * D_8009ED18 to 0, the dialog answer D_800A9418 to 0, D_800A10D4 to b and D_800A93C4 to a.
 *
 * Worth knowing:
 *   - The C reaches each from a variable before it (D_800A84F0 + 0x23C, D_8009ED0C + 0xC, D_800A93C8 + 0x50,
 *     D_800A10CC + 8, D_800A9358 + 0x6C); the addresses are those of the five names.
 */
void func_800E91A0_ovl1(s32 arg0, s32 arg1) {
    D_800A84F0.unk23C = 0x46;
    D_8009ED0C.unkC = 0;
    D_800A93C8.unk50 = 0;
    D_800A10CC.unk8 = arg1;
    D_800A9358.unk6C = arg0;
}
#endif
