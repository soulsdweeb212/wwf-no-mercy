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
    u8 pad0[0x6C];
    s32 unk6C;
} Unk800A9358;

#ifdef TARGET_PC
/* PC: the s32 at D_800A9358 + 0x6C is the variable D_800A93C4 (as func_800E91A0_ovl1). */
extern s32 D_800A93C4;
#else
extern Unk800A9358 D_800A9358;
#endif
void bcopy(void *, void *, s32);
s32 func_80130ACC_ovl3(void);

/* func_80130B38_ovl3 - name: keepChosenSide(ignored, entries)
 *
 * Keeps the match slots of the side chosen in D_800A9358 +0x6C (-1: entries whose first byte is 1; -2: those whose
 * first byte is 2): entries holds two bytes for each of the +0x112 slots, the side and the slot's number. The kept
 * slots (two each with rule flag 0 clear) move to the front, +0x112 becomes their count and rule flag 0x80000 is set.
 * Then sets up the next menu (func_80130ACC_ovl3) and returns its answer, the next state of overlay 1's save menu
 * (0x19 or 0xA).
 *
 * Terms:
 *   rule flags   the s32 at D_800A9478 + 0x104; bit 1 (2) is read as two slots a side, a team match (inferred).
 *   match slots  the 50 rows of 0xC bytes at D_800A9478 + 0x128: +0x0 a wrestler, +0x2 his costume in the low two bits,
 *                +0x3 a team or side byte (inferred).
 *   entry        one of a menu record's 0x88-byte entries (the record's +0x14 points to them): +0x4A its flags (bit 0
 *                hides it), +0x60 what it shows.
 *
 * Worth knowing:
 *   - The C defines it void; func_80130ACC_ovl3's answer is left in v0, where func_800EA774_ovl1 reads it.
 *   - ignored is not read.
 */
#ifdef TARGET_PC
/* PC: the N64 version is defined void; its last call, func_80130ACC_ovl3, leaves the next state in v0 (asm: the jal
 * at 0x80130D1C, then only the restores of the saved registers), and func_800EA774_ovl1 reads it. The PC version
 * returns it. ignored is not read (asm: a0 is never used). D_800A93C4: see above. */
s32 func_80130B38_ovl3(s32 ignored, u8 *entries) {
    Slot buf[24];
    s32 count;
    s32 i;

    (void)ignored; /* not read, as on the N64 */
    for (i = 0, count = 0; i < D_800A9478.unk112; i++, entries += 2) {
        if ((D_800A93C4 == -1 && entries[0] == 1) || (D_800A93C4 == -2 && entries[0] == 2)) {
            if (D_800A9478.unk104 & 1) {
                bcopy(&D_800A9478.unk128[entries[1]], &buf[count], sizeof(Slot));
            } else {
                bcopy(&D_800A9478.unk128[entries[1] * 2], &buf[count * 2], sizeof(Slot));
                bcopy(&D_800A9478.unk128[entries[1] * 2 + 1], &buf[count * 2 + 1], sizeof(Slot));
            }
            count++;
        }
    }
    D_800A9478.unk104 |= 0x80000;
    D_800A9478.unk112 = count;
    for (i = 0; i < count; i++) {
        if (D_800A9478.unk104 & 1) {
            bcopy(&buf[i], &D_800A9478.unk128[i], sizeof(Slot));
        } else {
            bcopy(&buf[i * 2], &D_800A9478.unk128[i * 2], sizeof(Slot));
            bcopy(&buf[i * 2 + 1], &D_800A9478.unk128[i * 2 + 1], sizeof(Slot));
        }
    }
    return func_80130ACC_ovl3();
}
#else
void func_80130B38_ovl3(s32 arg0, u8 *arg1) {
    Slot buf[24];
    s32 count;
    s32 i;

    for (i = 0, count = 0; i < D_800A9478.unk112; i++, arg1 += 2) {
        if ((D_800A9358.unk6C == -1 && arg1[0] == 1) || (D_800A9358.unk6C == -2 && arg1[0] == 2)) {
            if (D_800A9478.unk104 & 1) {
                bcopy(&D_800A9478.unk128[arg1[1]], &buf[count], sizeof(Slot));
            } else {
                bcopy(&D_800A9478.unk128[arg1[1] * 2], &buf[count * 2], sizeof(Slot));
                bcopy(&D_800A9478.unk128[arg1[1] * 2 + 1], &buf[count * 2 + 1], sizeof(Slot));
            }
            count++;
        }
    }
    D_800A9478.unk104 |= 0x80000;
    D_800A9478.unk112 = count;
    for (i = 0; i < count; i++) {
        if (D_800A9478.unk104 & 1) {
            bcopy(&buf[i], &D_800A9478.unk128[i], sizeof(Slot));
        } else {
            bcopy(&buf[i * 2], &D_800A9478.unk128[i * 2], sizeof(Slot));
            bcopy(&buf[i * 2 + 1], &D_800A9478.unk128[i * 2 + 1], sizeof(Slot));
        }
    }
    func_80130ACC_ovl3();
}
#endif
