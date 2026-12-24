#include "common.h"

typedef struct {
    s16 unk0;
    u8 unk2;
    u8 unk3;
    u8 unk4[8];
} Slot;

typedef struct {
    u8 pad0[0x104];
    s32 unk104;
    u8 pad108[0x112 - 0x108];
    s16 unk112;
    s16 unk114;
    s16 unk116;
    s16 unk118;
    u8 pad11A[0x128 - 0x11A];
    Slot unk128[0x32];
} Unk800A9478;

extern Unk800A9478 D_800A9478;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_801091F0_ovl3 */
s32 func_801091F0_ovl3(void);
#endif

/* func_80133308_ovl3 - name: fieldsListOfRules()
 *
 * The list of fields entries for the rule flags: (list << 8) | count, list 0 to 0xD and count 2 to 9 (game mode 7 is
 * treated as rule flag 0x200).
 *
 * Terms:
 *   game mode   func_801091F0_ovl3's answer, the s8 at +0x100 of the match settings D_800A9478.
 *   rule flags  the s32 at D_800A9478 + 0x104; bit 1 (2) is read as two slots a side, a team match (inferred).
 *   entry       one of a menu record's 0x88-byte entries (the record's +0x14 points to them): +0x4A its flags (bit 0
 *               hides it), +0x60 what it shows.
 *
 * Worth knowing:
 *   - When none of its tests holds (rule flag 0x80 without bits 0, 2 and 3, or no flag it knows), it returns two
 *     locals it never set: the registers s1 and s0 as its caller left them.
 */
s32 func_80133308_ovl3(void) {
    s32 a;
    s32 b;

    if (D_800A9478.unk104 & 0x80) {
        if (D_800A9478.unk104 & 1) {
            a = 6;
            b = 8;
        } else if (D_800A9478.unk104 & 8) {
            a = 8;
            b = 9;
        } else if (D_800A9478.unk104 & 4) {
            a = 7;
            b = 8;
        }
    } else if ((D_800A9478.unk104 & 0x200) || func_801091F0_ovl3() == 7) {
        a = 0xD;
        b = 8;
    } else if (D_800A9478.unk104 & 0x40) {
        a = 5;
        b = 2;
    } else if (D_800A9478.unk104 & 1) {
        a = 0;
        b = 9;
    } else if (D_800A9478.unk104 & 2) {
        a = 1;
        b = 9;
    } else if (D_800A9478.unk104 & 8) {
        a = 3;
        b = 9;
    } else if (D_800A9478.unk104 & 4) {
        a = 2;
        b = 8;
    } else if (D_800A9478.unk104 & 0x10) {
        a = 4;
        b = 2;
    }
    return (a << 8) | b;
}
