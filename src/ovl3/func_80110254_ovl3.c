#include "common.h"

typedef struct {
    u8 pad0[0x104];
    s32 unk104;
    u8 pad108[0xA];
    s16 unk112;
    s16 unk114;
    s16 unk116;
    s16 unk118;
} Game;

extern Game D_800A9478;

#ifdef TARGET_PC
/* PC: the rows of D_800A84F8 are port_decls.h's SaveEntry. */
typedef SaveEntry Res;
#else
typedef struct {
    u8 unk0;
    u8 unk1;
    s8 unk2;
    u8 unk3;
    s16 unk4;
    s8 unk6;
    s8 unk7;
} Res;
#endif

typedef struct {
    u8 pad0[8];
    Res unk8[1];
    u8 pad10[0x22C];
    s32 unk23C;
} S800A84F0;

#ifdef TARGET_PC
/* PC: D_800A84F0 is 8 bytes; its +0x8 is D_800A84F8 (port_decls.h), and its +0x23C the variable D_800A872C. */
extern SaveEntry D_800A84F8[16];
extern s32 D_800A872C;
#else
extern S800A84F0 D_800A84F0;
#endif

typedef struct {
    u8 pad0[0x14];
    s32 unk14;
    s32 unk18;
    u8 pad1C[8];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
} Work;

extern Work D_800A10E4;

typedef struct {
    u8 pad0[0x34];
    s32 unk34;
} Career;

extern Career D_800AA050;

typedef struct {
    u8 pad0[0x1C4];
    s32 unk1C4;
} Match;

extern Match D_800A8788;

typedef struct {
    u8 pad0[0x6C];
    s32 unk6C;
} S800A9358;

#ifdef TARGET_PC /* PC: D_800A9358 + 0x6C is the variable D_800A93C4 (as func_800E91A0_ovl1) */
extern s32 D_800A93C4;
#else
extern S800A9358 D_800A9358;
#endif

#ifdef TARGET_PC
/* PC: the word at D_8008F99C + 0xC4 is the variable D_8008FA60 (the main program's D_8008F99C ends there). */
extern s32 D_8008FA60;
#else
typedef struct {
    u8 pad0[0xC4];
    s32 unkC4;
} S8008F99C;

extern S8008F99C D_8008F99C;
#endif

typedef struct {
    u8 pad0[0x50];
    s32 unk50;
} S800A93C8;

#ifdef TARGET_PC /* PC: D_800A93C8 + 0x50 is the variable D_800A9418 (as func_800E91A0_ovl1) */
extern s32 D_800A9418;
#else
extern S800A93C8 D_800A93C8;
#endif

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} S800A10CC;

#ifdef TARGET_PC /* PC: D_800A10CC + 8 is the variable D_800A10D4 (as func_800E91A0_ovl1) */
extern s32 D_800A10D4;
#else
extern S800A10CC D_800A10CC;
#endif

extern s32 D_80158344;
extern s16 D_800457A4;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_801091F0_ovl3 */
s32 func_801091F0_ovl3(void);
#endif
s32 func_8010F900_ovl3(Res *);
s32 func_8010FE8C_ovl3(Res *);
void func_801100B4_ovl3(s32);
s32 func_8013B24C_ovl3(s32, s32, s32, s32, s32);
void func_800E3960_ovl1(void);
void func_800E3E64_ovl1(void);
void func_80130814_ovl3(void);

/* func_80110254_ovl3 - name: stepResultEntry()
 *
 * Runs the result entry of the record D_800A84F0 + 8 [D_800A10E4 + 0x30] in game modes 15 and 3 (func_8010FE8C_ovl3,
 * or func_8010F900_ovl3 with bit 6 of D_800A8788 + 0x1C4), and in game mode 3 acts on its result: a side chosen goes
 * on to overlay 1's next step or a match (func_8013B24C_ovl3), nothing chosen keeps the record's numbers.
 *
 * Terms:
 *   game mode  func_801091F0_ovl3's answer, the s8 at +0x100 of the match settings D_800A9478.
 */
void func_80110254_ovl3(void) {
    s32 r = -1;
#ifdef TARGET_PC /* PC: D_800A84F8, as above */
    Res *res = &D_800A84F8[D_800A10E4.unk30];
#else
    Res *res = &D_800A84F0.unk8[D_800A10E4.unk30];
#endif
    s32 mode;
    s32 n;

    switch (func_801091F0_ovl3()) {
        case 15:
            if (D_800A8788.unk1C4 & 0x40) {
                r = func_8010F900_ovl3(res);
                break;
            }
            if (D_800A9478.unk112 == 2) {
                D_800A10E4.unk28 = 0;
                if (D_80158344 == 1) {
                    r = D_800A9478.unk116;
                } else {
                    r = D_800A9478.unk118;
                }
                break;
            }
        case 3:
            r = func_8010FE8C_ovl3(res);
            break;
    }
    if (D_800A10E4.unk28 == 0) {
        mode = func_801091F0_ovl3();
        if (mode == 3) {
            if (r >= 0) {
#ifdef TARGET_PC /* PC: D_800A93C4, as above */
                D_800A93C4 = r;
#else
                D_800A9358.unk6C = r;
#endif
                if (D_800AA050.unk34 < 0) {
                    n = 2;
                } else {
                    n = 0xB;
#ifdef TARGET_PC /* PC: D_8008FA60, as above */
                    D_8008FA60 = 0;
#else
                    D_8008F99C.unkC4 = 0;
#endif
                }
                switch (D_800A10E4.unk14) {
                    case 1:
#ifdef TARGET_PC /* PC: D_800A872C, D_800A9418 and D_800A10D4, variables of their own, as above */
                        D_800A872C = 0x2F;
                        D_800A9418 = r;
                        D_800A10D4 = n;
#else
                        D_800A84F0.unk23C = 0x2F;
                        D_800A93C8.unk50 = r;
                        D_800A10CC.unk8 = n;
#endif
                        break;
                    case 2:
#ifdef TARGET_PC /* PC: D_800A93C4, as above */
                        D_800457A4 = func_8013B24C_ovl3(3, 2, 2, D_800A93C4, D_800457A4);
#else
                        D_800457A4 = func_8013B24C_ovl3(3, 2, 2, D_800A9358.unk6C, D_800457A4);
#endif
                        break;
                    default:
                        func_801100B4_ovl3(r);
                        D_800457A4 = func_8013B24C_ovl3(3, 0, n, 0, D_800457A4);
                        break;
                }
            } else {
                if (func_801091F0_ovl3() != 0xD || (D_800A9478.unk104 & 0x80000)) {
                    if (func_801091F0_ovl3() == mode) {
                        func_800E3960_ovl1();
                        func_800E3E64_ovl1();
                    }
                }
#ifdef TARGET_PC /* PC: D_800A84F8, as above */
                D_800A9478.unk116 = D_800A84F8[D_800A10E4.unk30].unk6;
                D_800A9478.unk118 = D_800A84F8[D_800A10E4.unk30].unk7;
#else
                D_800A9478.unk116 = D_800A84F0.unk8[D_800A10E4.unk30].unk6;
                D_800A9478.unk118 = D_800A84F0.unk8[D_800A10E4.unk30].unk7;
#endif
                func_80130814_ovl3();
            }
        }
        D_80158344 = 0;
    }
}
