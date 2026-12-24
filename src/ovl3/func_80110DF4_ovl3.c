#include "common.h"

typedef struct {
    u8 pad0[0x100];
    s8 unk100;
    u8 pad101[3];
    s32 unk104;
    u8 pad108[2];
    s16 unk10A;
} Game;

extern Game D_800A9478;

typedef struct {
    u8 pad0[0x34];
    s32 unk34;
} Career;

extern Career D_800AA050;

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2[2];
    u8 unk4[2];
    u8 pad6[0x2E];
} Rec;

typedef struct {
    u8 pad0[0x68];
    Rec unk68[1];
} Save;

extern Save D_800A3E48;

typedef struct {
    u8 pad0[0x18];
    s32 unk18;
} Unk800BD930;

#ifdef TARGET_PC
/* PC: the s32 at D_800BD930 + 0x18 is the variable D_800BD948 (D_800BD930 is the main program's message queue, which
 * ends there). */
extern s32 D_800BD948;
#else
extern Unk800BD930 D_800BD930;
#endif

s32 func_8000AE38(u32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801091F0_ovl3 */
s32 func_801091F0_ovl3(void);
#endif
void func_8010ABD8_ovl3(s32, s32, s32);

/* func_80110DF4_ovl3 - name: placeRecordWrestlers(setCount)
 *
 * Puts the wrestlers of the record D_800A3E48 +0x68 [D_800AA050 +0x34] (inferred: the current title or career entry)
 * into the match's slots with func_8010ABD8_ovl3: in game mode 3 one or two (two when bit 1 of the rule flags is set),
 * with flag 0x200 one, with bit 1 two into slots 2 and 3, else one into the last slot (D_800A9478 +0x10A - 1). With
 * setCount it also writes how many it placed to D_800BD930 +0x18 (game mode 3 and flag 0x200 only).
 *
 * Terms:
 *   game mode    func_801091F0_ovl3's answer, the s8 at +0x100 of the match settings D_800A9478.
 *   rule flags   the s32 at D_800A9478 + 0x104; bit 1 (2) is read as two slots a side, a team match (inferred).
 *   match slots  the 50 rows of 0xC bytes at D_800A9478 + 0x128: +0x0 a wrestler, +0x2 his costume in the low two bits,
 *                +0x3 a team or side byte (inferred).
 */
void func_80110DF4_ovl3(s32 arg0) {
    Rec *p = &D_800A3E48.unk68[D_800AA050.unk34];

    if (func_801091F0_ovl3() == 3) {
        if (D_800A9478.unk104 & 2) {
            func_8010ABD8_ovl3(0, func_8000AE38(p->unk2[0]), p->unk4[0]);
            func_8010ABD8_ovl3(1, func_8000AE38(p->unk2[1]), p->unk4[1]);
            if (arg0 != 0) {
#ifdef TARGET_PC /* PC: the s32 at D_800BD930 + 0x18 is the variable D_800BD948 (above) */
                D_800BD948 = 2;
#else
                D_800BD930.unk18 = 2;
#endif
            }
        } else {
            func_8010ABD8_ovl3(0, func_8000AE38(p->unk2[0]), p->unk4[0]);
            if (arg0 != 0) {
#ifdef TARGET_PC /* PC: the s32 at D_800BD930 + 0x18 is the variable D_800BD948 (above) */
                D_800BD948 = 1;
#else
                D_800BD930.unk18 = 1;
#endif
            }
        }
    } else if (D_800A9478.unk104 & 0x200) {
        func_8010ABD8_ovl3(0, func_8000AE38(p->unk2[0]), p->unk4[0]);
        if (arg0 != 0) {
#ifdef TARGET_PC /* PC: the s32 at D_800BD930 + 0x18 is the variable D_800BD948 (above) */
            D_800BD948 = 1;
#else
            D_800BD930.unk18 = 1;
#endif
        }
    } else if (D_800A9478.unk104 & 2) {
        func_8010ABD8_ovl3(2, func_8000AE38(p->unk2[0]), p->unk4[0]);
        func_8010ABD8_ovl3(3, func_8000AE38(p->unk2[1]), p->unk4[1]);
    } else {
        func_8010ABD8_ovl3(D_800A9478.unk10A - 1, func_8000AE38(p->unk2[0]), p->unk4[0]);
    }
}
