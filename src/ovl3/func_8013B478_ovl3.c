#include "common.h"

typedef struct {
    u16 unk0;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u16 unk6;
} Item;

typedef struct {
    Item unk0[6];
    u16 unk30;
    s16 unk32;
} Src;

typedef struct {
    u8 pad0[0x68];
    Src unk68[7];
} S800A3E48;

typedef struct {
    u8 pad0[0x34];
    s32 unk34;
    s8 unk38;
} S800AA050;

typedef struct {
    s8 unk0;
    s16 unk2[4];
    u8 unkA[0x14];
    u8 unk1E;
    u8 unk1F;
    u16 unk20;
} Team;

typedef struct {
    u8 pad0[0xD8];
    Team unkD8[0x19];
} S800BD4D0;

#ifdef TARGET_PC
/* PC: D_800BD4D0 is 0xD0 bytes; the rows at its +0xD8 are the variable D_800BD5A8 (as the developer boot's table). */
extern Team D_800BD5A8[0x19];
#else
extern S800BD4D0 D_800BD4D0;
#endif
extern S800A3E48 D_800A3E48;
extern S800AA050 D_800AA050;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_801091F0_ovl3 (group 1's section: it returns an s8) */
s32 func_801091F0_ovl3(void);
#endif

/* func_8013B478_ovl3 - name: wrestlerLockState(id, strict)
 *
 * Whether the wrestler id of the table D_800A3E48 (+0x68, rows of 0x34) may not be picked: returns its flags (+0x32)
 * when bit 0x10 is set, when bit 0 is set and strict is not 0, or when the flags are exactly 1 outside game mode 3;
 * in game mode 2 returns (D_800AA050 +0x38) * 16 | 0x10 when the first team row of D_800BD4D0 +0xD8 with a name has
 * a member (inferred); else 0.
 *
 * Terms:
 *   game mode  func_801091F0_ovl3's answer, the s8 at +0x100 of the match settings D_800A9478.
 */
s32 func_8013B478_ovl3(s32 arg0, s32 arg1) {
    Src *src = &D_800A3E48.unk68[arg0];
    s32 r = 0;
    s32 kind = func_801091F0_ovl3();
    s32 i;

    if ((src->unk32 & 0x10) || ((src->unk32 & 1) && arg1 != 0) || ((src->unk32 == 1) & (kind != 3))) {
        r = src->unk32;
    } else if (kind == 2) {
#ifdef TARGET_PC
        /* PC: D_800BD5A8 (see above) */
        for (i = 0; i < 0xF; i++) {
            if (D_800BD5A8[i].unk2[0] == 0) {
                break;
            }
            if (D_800BD5A8[i].unk0 >= 0) {
                r = (D_800AA050.unk38 * 0x10) | 0x10;
                break;
            }
        }
#else
        for (i = 0; i < 0xF; i++) {
            if (D_800BD4D0.unkD8[i].unk2[0] == 0) {
                break;
            }
            if (D_800BD4D0.unkD8[i].unk0 >= 0) {
                r = (D_800AA050.unk38 * 0x10) | 0x10;
                break;
            }
        }
#endif
    }
    return r;
}
