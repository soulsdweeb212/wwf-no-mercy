#include "common.h"

typedef struct {
    s16 id;
    u8 unk2;
    u8 unk3;
    u8 unk4[8];
} Entry;

typedef struct {
    u8 pad0[0x100];
    s8 unk100;
    u8 pad101[3];
    s32 unk104;
    u16 unk108;
    u8 pad10A[8];
    s16 unk112;
    s16 unk114;
    s16 unk116;
    s16 unk118;
    u8 pad11A[0xE];
    Entry unk128[0x32];
} S800A9478;

extern S800A9478 D_800A9478;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8010B254_ovl3 */
void func_8010B254_ovl3(s32, s32, s32);
#endif

/* func_8010B428_ovl3 - name: placeSlotWrestler(slot, index, flags, level)
 *
 * func_8010B254_ovl3 for the wrestler of match slot index, with the slot's +2 (costume and flags) ORed with flags.
 *
 * Terms:
 *   match slots  the 50 rows of 0xC bytes at D_800A9478 + 0x128: +0x0 a wrestler, +0x2 his costume in the low two bits,
 *                +0x3 a team or side byte (inferred).
 *
 * Worth knowing:
 *   - The C declares three parameters: its caller's a3 reaches func_8010B254_ovl3 unchanged as level.
 */
#ifdef TARGET_PC
/* PC: the N64 function takes three parameters and calls func_8010B254_ovl3 with three: its caller's a3 (level)
 * reaches it unchanged as the fourth (no instruction writes a3 before the jal). The PC takes level and passes it on
 * (port_decls.h). */
void func_8010B428_ovl3(s32 slot, s32 index, s32 flags, s32 level) {
    s32 wrestler = D_800A9478.unk128[index].id;
    s32 costumeFlags = D_800A9478.unk128[index].unk2 | flags;
    func_8010B254_ovl3(slot, wrestler, costumeFlags, level);
}
#else
void func_8010B428_ovl3(s32 arg0, s32 i, s32 flags) {
    func_8010B254_ovl3(arg0, D_800A9478.unk128[i].id, D_800A9478.unk128[i].unk2 | flags);
}
#endif
