#include "common.h"

#ifdef TARGET_PC
/* PC: D_800A9478 is port_decls.h's MatchRules, and D_800A9578 its field +0x100, the only variable there (docs/port.md,
 * "Names inside other objects"). */
typedef MatchRules S800A9478;
#define D_800A9578 D_800A9478.unk100
#else
typedef struct {
    u8 pad0[0x100];
    s8 unk100;
    u8 pad101[3];
    s32 unk104;
    u16 unk108;
} S800A9478;
#endif

s32 func_800E87E0_ovl1(s32, s32);
void func_800E3F28_ovl1(void);
extern s16 D_800457A6;
extern s32 D_800A10D4;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_800A9344, and D_800A9345 is its second byte */
extern u8 D_800A9344[];
extern u8 D_800A9345[];
#endif
extern s32 D_800A9418;
extern S800A9478 D_800A9478;
#ifndef TARGET_PC /* on PC, D_800A9578 is a field of D_800A9478 (above) */
extern s8 D_800A9578;
#endif

/* func_8010B454_ovl2 - name: finishScreenAfterFade()
 *
 * Fades the screen to black (func_800E87E0_ovl1 moves the fade D_801056D0 towards 0xFF by 8) and returns 0 until it
 * is there. Then sets D_800457A6 to 2 when D_800A10D4 is 2, and acts on D_800A9418: 0 calls func_800E3F28_ovl1 when
 * D_800A9578 is 3, clears bit 0x80000 of the rule flags (D_800A9478 + 0x104) and sets D_800457A6 to 0xB when
 * D_800A10D4 is 0xB; 7 gives 0x6D; 9 drops the first entry of the list D_800A9344. While the list is not empty it
 * sets D_800A9418 back to 9 and returns 0x23 (the screen queueScreen, func_801068F8_ovl2, sets); else, when
 * D_800A10D4 is 0x2A, it sets D_800457A6 to 0 and returns 0x6D. Returns the next screen number (0x28 by default).
 *
 * Worth knowing:
 *   - The list's second byte has a name of its own in the C, D_800A9345.
 */
s32 func_8010B454_ovl2(void) {
    s32 r = 0;
    s32 i;

    if (func_800E87E0_ovl1(0xFF, 8) == 0) {
        r = 0x28;
        if (D_800A10D4 == 2) {
            D_800457A6 = 2;
        }
        switch (D_800A9418) {
        case 0:
            if (D_800A9578 != 13) {
                if (D_800A9578 == 3) {
                    func_800E3F28_ovl1();
                }
            }
            D_800A9478.unk104 &= ~0x80000;
            if (D_800A10D4 == 0xB) {
                D_800457A6 = 0xB;
            }
            break;
        case 7:
            r = 0x6D;
            break;
        case 9:
            i = 0;
            do {
#ifdef TARGET_PC
                /* PC: D_800A9345 starts at the list's second byte, so its element i is D_800A9344[i + 1]. */
                D_800A9344[i] = D_800A9344[i + 1];
#else
                D_800A9344[i] = D_800A9345[i];
#endif
                i++;
            } while (D_800A9344[i] != 0xFF);
            break;
        }
        if (D_800A9344[0] != 0xFF) {
            D_800A9418 = 9;
            r = 0x23;
        } else if (D_800A10D4 == 0x2A) {
            D_800457A6 = 0;
            r = 0x6D;
        }
    }
    return r;
}
