#include "common.h"

#ifdef TARGET_PC
/* PC: the names below are places inside larger objects, the only variables there (docs/port.md, "Names inside other
 * objects"): D_800A10EC is the s32 at +8 of D_800A10E4, D_800A957C the field +0x104 of the record D_800A9478
 * (port_decls.h, MatchRules). */
extern s32 D_800A10E4[];
#define D_800A10EC D_800A10E4[2]
extern MatchRules D_800A9478;
#define D_800A957C D_800A9478.unk104
#else
extern s32 D_800A10EC;
extern u32 D_800A957C;
#endif

/* func_80109AB8_ovl2 - name: findWinnerSlot()
 *
 * Returns the slot of the match's winner from the result bits D_800A10EC, by the kind of match (the rule flags'
 * low 12 bits, D_800A957C):
 *   - kind 4: bit 1, 2 or 4 gives slot 0, 1 or 2;
 *   - kind 1: bit 1 or 2 gives slot 0 or 1;
 *   - kind 0x200: always -1;
 *   - other kinds: bit 0x200 gives 0 and bit 0x100 gives 2.
 * Returns -1 when no such bit is set.
 *
 * Worth knowing:
 *   - Overlay 4's recordDecision (func_80118A20) puts a bit per winner into D_800A10EC; that the low bits name the
 *     winning slots, and 0x100 and 0x200 the two sides of a team match, is inferred.
 *   - runMatchScreen (func_8010B778_ovl2) keeps the result as the current wrestler D_80133B94 on its screen 0x1F.
 */
s32 func_80109AB8_ovl2(void) {
    s32 r = -1;

    switch (D_800A957C & 0xFFF) {
    case 4:
        if (D_800A10EC & 1) {
            r = 0;
        } else if (D_800A10EC & 2) {
            r = 1;
        } else if (D_800A10EC & 4) {
            r = 2;
        }
        break;
    case 1:
        if (D_800A10EC & 1) {
            r = 0;
        } else if (D_800A10EC & 2) {
            r = 1;
        }
        break;
    case 0x200:
        break;
    default:
        if (D_800A10EC & 0x200) {
            r = 0;
        } else if (D_800A10EC & 0x100) {
            r = 2;
        }
        break;
    }
    return r;
}
