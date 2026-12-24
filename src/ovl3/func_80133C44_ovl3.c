#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif

typedef struct {
    u8 pad0[0x104];
    s32 unk104;
} Unk800A9478;

extern Unk800A9478 D_800A9478;
#ifdef TARGET_PC
/* PC: D_801595B2 is a place inside the screens D_80158360 (port_decls.h). */
#define D_801595B2 (D_80158360[15].unkA)
#else
extern u16 D_801595B2;
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801091F0_ovl3 */
s32 func_801091F0_ovl3(void);
#endif
s32 func_8010B63C_ovl3(s32);

/* func_80133C44_ovl3 - name: fieldsMenuAllowed()
 *
 * 0 in game modes 7 and 8, with rule flag 0x100000, when func_8010B63C_ovl3(0) is 0x11 or 0x12, or in mode 2 when
 * D_801595B2 is 2; else 1.
 *
 * Terms:
 *   game mode   func_801091F0_ovl3's answer, the s8 at +0x100 of the match settings D_800A9478.
 *   rule flags  the s32 at D_800A9478 + 0x104; bit 1 (2) is read as two slots a side, a team match (inferred).
 */
s32 func_80133C44_ovl3(void) {
    s32 n = func_801091F0_ovl3();

    if (n == 7 || n == 8) {
        return 0;
    }
    if (D_800A9478.unk104 & 0x100000) {
        return 0;
    }
    if (func_8010B63C_ovl3(0) == 0x12) {
        return 0;
    }
    if (func_8010B63C_ovl3(0) == 0x11) {
        return 0;
    }
    if (n == 2 && D_801595B2 == 2) {
        return 0;
    }
    return 1;
}
