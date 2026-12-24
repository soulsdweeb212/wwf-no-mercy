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

typedef struct {
    u8 unk0;
    s8 unk1;
    s8 unk2;
    u8 unk3;
} Ent;

typedef struct {
    u8 pad0[0xF];
    u8 unkF[0xC];
    u8 pad1B[0x22 - 0x1B];
} Team;

typedef struct {
    u8 pad0[0x1290];
    s8 unk1290;
} Unk800A4480;

typedef struct {
    u8 pad0[0x70];
    u8 unk70[12];
} Unk800A9FD4;

extern u16 D_801595B2;
extern s8 D_800BD5A1;
extern Team D_800BD5A8[];
extern Unk800A4480 D_800A4480;
extern Unk800A9FD4 D_800A9FD4;
Ent *func_8013B0E4_ovl3(void);
s32 func_801091F0_ovl3(void);
void func_800E39C0_ovl1(void);
void func_800E2BC0_ovl1(s32);
void bcopy(void *, void *, s32);

/* func_801337A8_ovl3 - name: selectFieldsOfRules(keep)
 *
 * Makes the fields record of the match the current one (selectFieldsRecord, func_800E2BC0_ovl1): with rule flag
 * 0x100000 the one of func_8013B0E4_ovl3's +3; in game mode 3 the saved one (func_800E39C0_ovl1); in mode 2 (unless
 * keep) 12 bytes from a row of D_800BD5A8; mode 8 none; otherwise record 0x4B to 0x58 or 0xE by the rule flags.
 *
 * Terms:
 *   game mode   func_801091F0_ovl3's answer, the s8 at +0x100 of the match settings D_800A9478.
 *   rule flags  the s32 at D_800A9478 + 0x104; bit 1 (2) is read as two slots a side, a team match (inferred).
 */
void func_801337A8_ovl3(s32 arg0) {
    if (D_800A9478.unk104 & 0x100000) {
        func_800E2BC0_ovl1((func_8013B0E4_ovl3()->unk3 & 0xF) + 0x44);
        return;
    }
    switch (func_801091F0_ovl3()) {
    case 3:
        func_800E39C0_ovl1();
        break;
    case 2:
        if (arg0 == 0) {
            if (D_801595B2 == 2) {
                bcopy(D_800BD5A8[D_800BD5A1].unkF, D_800A9FD4.unk70, 12);
            } else {
                bcopy(D_800BD5A8[D_800A4480.unk1290].unkF, D_800A9FD4.unk70, 12);
            }
        }
        break;
    case 8:
        break;
    default:
        if (D_800A9478.unk104 & 0x80) {
            if (D_800A9478.unk104 & 1) {
                func_800E2BC0_ovl1(0x51);
            } else if (D_800A9478.unk104 & 4) {
                func_800E2BC0_ovl1(0x52);
            } else if (D_800A9478.unk104 & 8) {
                func_800E2BC0_ovl1(0x53);
            }
        } else if (D_800A9478.unk104 & 0x100) {
            if (D_800A9478.unk104 & 1) {
                func_800E2BC0_ovl1(0x54);
            } else if (D_800A9478.unk104 & 2) {
                func_800E2BC0_ovl1(0x55);
            } else if (D_800A9478.unk104 & 4) {
                func_800E2BC0_ovl1(0x56);
            } else if (D_800A9478.unk104 & 8) {
                func_800E2BC0_ovl1(0x57);
            }
        } else if (D_800A9478.unk104 & 0x40) {
            func_800E2BC0_ovl1(0x50);
        } else if (D_800A9478.unk104 & 1) {
            func_800E2BC0_ovl1(0x4B);
        } else if (D_800A9478.unk104 & 2) {
            func_800E2BC0_ovl1(0x4C);
        } else if (D_800A9478.unk104 & 4) {
            func_800E2BC0_ovl1(0x4D);
        } else if (D_800A9478.unk104 & 8) {
            func_800E2BC0_ovl1(0x4E);
        } else if (D_800A9478.unk104 & 0x10) {
            func_800E2BC0_ovl1(0x4F);
        } else if (D_800A9478.unk104 & 0x200) {
            func_800E2BC0_ovl1(0x58);
        } else if (D_800A9478.unk104 & 0x20) {
            func_800E2BC0_ovl1(0xE);
        }
        break;
    }
}
