#include "common.h"

#ifdef TARGET_PC
/* PC: the slots are port_decls.h's MatchSlot, the table at +0x128 of D_800A9478 (MatchRules), which the N64 names
 * D_800A95A0; D_800A957C is that record's rule flags at +0x104 (docs/port.md, "Names inside other objects"). */
typedef MatchSlot Slot;
extern MatchRules D_800A9478;
#define D_800A957C D_800A9478.unk104
#define D_800A95A0 D_800A9478.unk128
#else
typedef struct {
    s16 unk0;
    u8 unk2;
    u8 unk3;
    u8 pad4[8];
} Slot;
#endif

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
} Packed;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000AE38 */
s32 func_8000AE38(u8);
#endif
#ifndef TARGET_PC /* on PC, see above */
extern u32 D_800A957C;
extern Slot D_800A95A0[];
#endif

/* func_800E39EC_ovl1 - name: unpackSlots(packed)
 *
 * Unpacks 16 three-byte entries into the 12-byte slots of D_800A95A0: two wrestler numbers (each through
 * func_8000AE38) and three 2-bit fields. When bit 1 of D_800A957C is set each entry fills two
 * slots, else one (inferred: tag team pairs).
 *
 * Worth knowing:
 *   - D_800A95A0 is the table at +0x128 of the match settings D_800A9478, and D_800A957C their rule flags at +0x104.
 */
void func_800E39EC_ovl1(Packed *arg0) {
    s32 flag = (D_800A957C & 2) != 0;
    Slot *p;
    s32 i;

    for (p = D_800A95A0, i = 0; i < 16; i++, p += flag + 1, arg0++) {
        p[0].unk0 = func_8000AE38(arg0->unk0);
        p[0].unk2 = arg0->unk2 & 3;
        p[flag].unk0 = func_8000AE38(arg0->unk1);
        p[flag].unk2 = (arg0->unk2 >> 2) & 3;
        p[0].unk3 = (arg0->unk2 >> 4) & 3;
    }
}
