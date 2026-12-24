#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 4 uses 0x8016B920 for a variable of its own; overlay 3's is D_8016B920_ovl3 (pc_rules 3.9; port_decls.h
 * says what the N64 reads there). Overlay 1's files name the overlay 3 variables D_80158360_ovl3 and D_8015832C_ovl3
 * (they lie where overlay 2 has memory of its own); overlay 3 uses the same names, so both reach one variable each. */
#define D_8016B920 D_8016B920_ovl3
#define D_80158360 D_80158360_ovl3
#define D_8015832C D_8015832C_ovl3
#endif

typedef struct {
    u8 pad0[0x104];
    s32 unk104;
} Game;

typedef struct {
    u8 pad0[0xC4];
    s32 unkC4;
} S8008F99C;

typedef struct {
    u8 pad0[0x34];
    s32 unk34;
} S800AA050;

typedef struct {
    u8 pad0[4];
    s8 unk4;
    s8 unk5;
} S800A945C;

typedef struct {
    u8 pad0[0x24BD];
    s8 unk24BD;
} S800A1974;

extern Game D_800A9478;
#ifdef TARGET_PC
/* PC: the word at D_8008F99C + 0xC4 is the variable D_8008FA60 (the main program's D_8008F99C ends there).
 * D_800A4038 and D_800A8958 hold an s32 for each entrant, of which the N64 reads the low 16 bits and the low byte by
 * their addresses (+2 and +3). 0x8015961C lies inside screen 15 of D_80158360 (port_decls.h). */
extern s32 D_8008FA60;
extern s32 D_800A4038[];
extern s32 D_800A8958[];
#else
extern S8008F99C D_8008F99C;
extern u16 D_800A4038[];
extern s8 D_800A8958[];
#endif
/* addresses as in the ROM; what these two tables are is not known */
extern u16 D_8016B920[];
#ifndef TARGET_PC /* on PC, the byte is read from screen 15's node (screen15_matrix_byte below) */
extern s8 D_8015961C[];
#endif
extern S800AA050 D_800AA050;
extern S800A945C D_800A945C;
#ifdef TARGET_PC
/* PC: the s8 at D_800A1974 + 0x24BD is the variable D_800A3E31 (D_800A1974 ends at + 0x244C). */
extern s8 D_800A3E31;
#else
extern S800A1974 D_800A1974;
#endif
extern s16 D_8015832C;
void func_800E665C_ovl1(s32, u16, s32, u16, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801091F0_ovl3 */
s32 func_801091F0_ovl3(void);
#endif
s32 func_80138360_ovl3(void);
s32 func_80139A44_ovl3(s32);
void func_8012D2EC_ovl3(s32);

/* func_8010A19C_ovl3 - name: leaveToPairPick()
 *
 * Writes the wrestlers just chosen into the pair row numbered D_800AA050 + 0x34 (func_800E665C_ovl1): in a team match
 * entrants n and n + 1 with their costumes (D_800A4038, D_800A8958), with bit 0x200 of the rule flags the u16
 * D_8016B920[n] and the byte D_8015961C[2n + 1], otherwise entrant n alone (n = D_8008F99C + 0xC4). Then clears that
 * row number and returns the screen to go to: in game mode 2 the one func_80139A44_ovl3 gives for
 * func_80138360_ovl3's answer, otherwise D_800A945C + 4 (func_8012D2EC_ovl3 sets it up), with D_800A1974 + 0x24BD
 * and D_800A945C + 5 set from it. Empties the back stack.
 *
 * Terms:
 *   game mode   func_801091F0_ovl3's answer, the s8 at +0x100 of the match settings D_800A9478.
 *   rule flags  the s32 at D_800A9478 + 0x104; bit 1 (2) is read as two slots a side, a team match (inferred).
 *   back stack  D_80158218, up to 0x40 halfwords (a screen in the low byte, its chosen entry in the high byte),
 *               D_8015832C the number on it; func_8010B5D4_ovl3 pushes, func_8010B66C_ovl3 pops.
 *   screen      one of the menus' 0x2B screens, each with a 0x138-byte menu record in D_80158360; D_800457A4 is the one
 *               shown.
 *
 * Worth knowing:
 *   - The C reads the low 16 bits of each s32 of D_800A4038 and the low byte of each s32 of D_800A8958 (big-endian
 *     offsets +2 and +3).
 *   - 0x8016B920 lies past overlay 3's memory and 0x8015961C inside screen 15's record (its +0x74). Overlay 4 keeps
 *     variables of its own at both addresses, and the bytes read look like its match wrestlers and their costumes:
 *     this path looks written for overlay 4's memory (inferred).
 */
#ifdef TARGET_PC
/* PC: the N64 reads the s8 at 0x8015961C + byteIndex, which lies in screen 15's node (D_80158360[15], node at +0x58),
 * at byte byteIndex of its local matrix (+0x1C, 16 floats): a byte of a big-endian float. This takes the same byte
 * from the float's value. */
static s8 screen15_matrix_byte(s32 byteIndex) {
    f32 *matrix = &D_80158360[15].unk58.local[0][0];
    union {
        f32 f;
        u32 bits;
    } value;
    s32 shift = 24 - 8 * (byteIndex % 4);

    value.f = matrix[byteIndex / 4];
    return (s8)(value.bits >> shift);
}

/* PC: the entrants' wrestlers and costumes are the low 16 bits and the low byte of D_800A4038's and D_800A8958's s32s
 * (above); n is D_8008FA60. */
s32 func_8010A19C_ovl3(void) {
    s32 n = D_8008FA60;
    s32 r;

    if (D_800A9478.unk104 & 2) {
        s32 id = D_800AA050.unk34;

        u16 wrestler = (u16)D_800A4038[n];
        s8 costume = (s8)D_800A8958[n];
        u16 partner = (u16)D_800A4038[n + 1];
        s8 partnerCostume = (s8)D_800A8958[n + 1];

        func_800E665C_ovl1(id, wrestler, costume, partner, partnerCostume);
    } else if (D_800A9478.unk104 & 0x200) {
        s8 costume = screen15_matrix_byte(n * 2 + 1);

        func_800E665C_ovl1(D_800AA050.unk34, D_8016B920[n], costume, 0, 0);
    } else {
        u16 wrestler = (u16)D_800A4038[n];
        s8 costume = (s8)D_800A8958[n];

        func_800E665C_ovl1(D_800AA050.unk34, wrestler, costume, 0, 0);
    }
    D_800AA050.unk34 = -1;
    if (func_801091F0_ovl3() == 2) {
        r = func_80139A44_ovl3(func_80138360_ovl3());
        D_8015832C = 0;
    } else {
        S800A945C *q = &D_800A945C;

        func_8012D2EC_ovl3(q->unk4);
        r = q->unk4;
        D_8015832C = 0;
        D_800A3E31 = -r;
        q->unk5 = q->unk4 - 2;
    }
    return r;
}
#else
s32 func_8010A19C_ovl3(void) {
    s32 n = D_8008F99C.unkC4;
    s32 r;

    if (D_800A9478.unk104 & 2) {
        s32 id = D_800AA050.unk34;

        func_800E665C_ovl1(id, D_800A4038[n * 2 + 1], D_800A8958[n * 4 + 3], D_800A4038[n * 2 + 3], D_800A8958[n * 4 + 7]);
    } else if (D_800A9478.unk104 & 0x200) {
        func_800E665C_ovl1(D_800AA050.unk34, D_8016B920[n], D_8015961C[n * 2 + 1], 0, 0);
    } else {
        func_800E665C_ovl1(D_800AA050.unk34, D_800A4038[n * 2 + 1], D_800A8958[n * 4 + 3], 0, 0);
    }
    D_800AA050.unk34 = -1;
    if (func_801091F0_ovl3() == 2) {
        r = func_80139A44_ovl3(func_80138360_ovl3());
        D_8015832C = 0;
    } else {
        S800A945C *q = &D_800A945C;

        func_8012D2EC_ovl3(q->unk4);
        r = q->unk4;
        D_8015832C = 0;
        D_800A1974.unk24BD = -r;
        q->unk5 = q->unk4 - 2;
    }
    return r;
}
#endif
