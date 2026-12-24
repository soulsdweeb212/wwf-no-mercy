#include "common.h"

typedef struct {
    u8 pad0[4];
    s16 unk4[4];
} S8009ED0C;

typedef struct {
    u8 pad0[0xC];
    u8 unkC;
} S800A945C;

typedef struct {
    u8 pad0[0x18];
    u8 unk18[0x28];
} S800A98C8;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_801091F0_ovl3 */
s32 func_801091F0_ovl3(void);
#endif
extern S8009ED0C D_8009ED0C;
extern S800A945C D_800A945C;
extern S800A98C8 D_800A98C8;
extern u8 D_801500B4[];

/* func_80135E7C_ovl3 - name: setEntrantLevels()
 *
 * Outside game mode 8: gives the 40 entrants the level D_801500B4[D_800A945C +0xC] (D_800A98C8 +0x18), and the first
 * four the same in D_8009ED0C +4.
 *
 * Terms:
 *   game mode  func_801091F0_ovl3's answer, the s8 at +0x100 of the match settings D_800A9478.
 */
void func_80135E7C_ovl3(void) {
    s32 i;
    s32 n;
    s32 v;

    if (func_801091F0_ovl3() != 8) {
        n = D_800A945C.unkC;
#ifdef TARGET_PC
        /* PC: the first four stores into D_8009ED0C in a loop of their own, so that the tools see its index stay below
         * 4; every round of the N64 loop stores the same value. */
        for (i = 0; i < 0x28; i++) {
            v = D_801500B4[n];
            D_800A98C8.unk18[i] = v;
        }
        for (i = 0; i < 4; i++) {
            D_8009ED0C.unk4[i] = v;
        }
#else
        for (i = 0; i < 0x28; i++) {
            v = D_801500B4[n];
            D_800A98C8.unk18[i] = v;
            if (i < 4) {
                D_8009ED0C.unk4[i] = v;
            }
        }
#endif
    }
}
