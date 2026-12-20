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
