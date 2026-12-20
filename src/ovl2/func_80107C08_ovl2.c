#include "common.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 pad4[0x30];
} Title;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000AE38 */
s32 func_8000AE38(u8);
#endif
extern s8 D_80091CB5[];
extern u8 D_80097EB8[];
#ifdef TARGET_PC
/* PC: D_800A3EB2 is +0x6A of D_800A3E48, the first pair of each of its seven groups of wrestler pairs (port_decls.h,
 * SavedPairGroup), and D_800A9578 the field +0x100 of D_800A9478 (port_decls.h, MatchRules): on the PC only
 * D_800A3E48 and D_800A9478 are variables. */
typedef struct PairGroups {
    u8 pad0[0x68];
    SavedPairGroup unk68[7]; /* N64 +0x68 */
} PairGroups;
_Static_assert(sizeof(PairGroups) == 0x1D4, "D_800A3E48 keeps the N64's 0x1D4 bytes");
extern PairGroups D_800A3E48;
extern MatchRules D_800A9478;
#define D_800A9578 D_800A9478.unk100
#else
extern Title D_800A3EB2[];
extern s8 D_800A9578;
#endif
extern u16 D_800A9984[];
#ifdef TARGET_PC
/* PC: D_800AA084 is the s32 at +0x34 of overlay 4's D_800AA050, the only variable there (docs/port.md, "Names inside
 * other objects"). */
extern s32 D_800AA050[];
#define D_800AA084 D_800AA050[0x34 / 4]
#else
extern s32 D_800AA084;
#endif

/* func_80107C08_ovl2 - name: findTitleHolder(id, costume)
 *
 * Returns which of the four slots (D_80091CB5) holds the wrestler id with costume, or D_800AA084 when the record
 * D_800A3EB2[D_800AA084] names that wrestler in either of its two places; -1 when none does or D_800AA084 is
 * negative (inferred: the holder of the title that the screen shows).
 */
s32 func_80107C08_ovl2(s32 arg0, s32 arg1) {
    s32 found;
    s32 i;

    if (D_800AA084 >= 0) {
        found = 0;
        if (D_800A9578 == 8) {
            for (i = 0; i < 4; i++) {
                if (D_80091CB5[i] >= 0) {
                    found = 1;
                    if (D_800A9984[i] == arg0 && D_80097EB8[i] == arg1) {
                        return D_80091CB5[i];
                    }
                }
            }
        }
#ifdef TARGET_PC
        /* PC: the N64's Title view starts at +2 of the pair: its unk0 and unk1 are the two wrestlers' rows (pair->unk2,
         * pair->unk3), its unk2 and unk3 their costumes (pair->unk4, pair->unk5). */
        if (found == 0) {
            SavedPair *pair = &D_800A3E48.unk68[D_800AA084].unk0[0];

            if ((func_8000AE38(pair->unk2) == arg0 && pair->unk4 == arg1) ||
                (func_8000AE38(pair->unk3) == arg0 && pair->unk5 == arg1)) {
                return D_800AA084;
            }
        }
#else
        if (found == 0) {
            if ((func_8000AE38(D_800A3EB2[D_800AA084].unk0) == arg0 && D_800A3EB2[D_800AA084].unk2 == arg1) ||
                (func_8000AE38(D_800A3EB2[D_800AA084].unk1) == arg0 && D_800A3EB2[D_800AA084].unk3 == arg1)) {
                return D_800AA084;
            }
        }
#endif
    }
    return -1;
}
