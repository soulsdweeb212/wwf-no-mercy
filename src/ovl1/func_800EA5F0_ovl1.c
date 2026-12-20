#include "common.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    s16 unk2;
    u8 pad4[0x1E];
} SrcEntry;

extern s8 D_800A5710;
#ifdef TARGET_PC
/* PC: D_800A9578 and D_800A957C are the fields +0x100 and +0x104 of the record D_800A9478 (port_decls.h, MatchRules),
 * the only variable there. */
extern MatchRules D_800A9478;
#define D_800A9578 D_800A9478.unk100
#define D_800A957C D_800A9478.unk104
#else
extern s8 D_800A9578;
extern u32 D_800A957C;
#endif
extern SrcEntry D_800BD5A8[];

/* func_800EA5F0_ovl1 - name: getMatchKindCode()
 *
 * Returns a code a | (b << 8). a: 4 with rule flag 0x100000; else 1 when D_800A9578 is 0; when D_800A9578 is 2, a
 * value from the place D_800A5710 among the entries of D_800BD5A8 (0xF at most, up to the first whose +2 is 0): 3 for
 * the last, 2 for the one before, else D_800A5710 + 5; 0 for other values of D_800A9578. b: 1, 2 or 3 for the rule
 * flags' low 12 bits 1, 2 or 0x200, else 4.
 *
 * Worth knowing:
 *   - D_800A9578 and D_800A957C are +0x100 and +0x104 of D_800A9478 (the match rules).
 *   - What a and b select is not known.
 */
s32 func_800EA5F0_ovl1(void) {
    s32 b = 0;
    s32 a = 0;
    s32 i;

    if (D_800A957C & 0x100000) {
        a = 4;
    } else if (D_800A9578 != 0) {
        if (D_800A9578 == 2) {
            for (i = 0; i < 15; i++) {
                if (D_800BD5A8[i].unk2 == 0) {
                    break;
                }
            }
            if (D_800A5710 == i - 1) {
                a = 3;
            } else if (D_800A5710 == i - 2) {
                a = 2;
            } else {
                a = D_800A5710 + 5;
            }
        }
    } else {
        a = 1;
    }
    if (b == 0) {
        switch (D_800A957C & 0xFFF) {
            case 1:
                b = 1;
                break;
            case 2:
                b = 2;
                break;
            case 0x200:
                b = 3;
                break;
            default:
                b = 4;
                break;
        }
    }
    return a | (b << 8);
}
