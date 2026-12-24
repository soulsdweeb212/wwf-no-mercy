#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 4 uses 0x801500E0 for a variable of its own; overlay 3's is D_801500E0_ovl3. */
#define D_801500E0 D_801500E0_ovl3
#endif

typedef struct {
    u8 pad0[0x104];
    s32 unk104;
} Game;

typedef struct {
    u8 pad0[6];
    u8 unk6;
    u8 unk7;
    u8 unk8[4];
    s16 unkC[4][4];
    s16 unk2C[4][4];
    s16 unk4C[4][4];
    u8 pad6C[0x14];
    s8 unk80;
} S8009FDEC;

typedef struct {
    u8 pad0[6];
    s8 unk6;
} S800A945C;

typedef struct {
    u8 pad0[0x28];
    s16 unk28;
} S800A875C;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s32 unk8;
} Fall;

typedef struct {
    u8 pad0[0x68];
    Fall unk68[1];
} S800A8458;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_801091F0_ovl3 */
s32 func_801091F0_ovl3(void);
#endif
s32 func_80036110(void);
s32 func_8000AD94(s32, s32);
void func_80137E40_ovl3(void);
extern Game D_800A9478;
extern S8009FDEC D_8009FDEC;
extern S800A945C D_800A945C;
extern S800A875C D_800A875C;
extern S800A8458 D_800A8458;
#ifdef TARGET_PC
/* PC: D_800A10EC is the 32-bit word at +8 of D_800A10E4 (a name inside another object). */
extern u32 D_800A10E4[];
#define D_800A10EC D_800A10E4[2]
#else
extern u32 D_800A10EC; /* D_800A10E4 + 8, the result's bits */
#endif
extern s32 D_800A9950;
extern s32 D_800A4038[];
extern u8 D_801500C4[];
extern u8 D_801500E0[];

/* func_8013843C_ovl3 - name: makeUpMatchResult()
 *
 * Makes up the result of a match that was not played (the file's own comment) and returns 0. The result's bits go to
 * D_800A10EC (D_800A10E4 + 8): with rule flag 0x200 or 4, one of the bits 1, 2, 4 and 8 at random (with flag 4 then
 * 0x10, 0x20, 0x40 or 0xF instead); otherwise seven random draws give 0x201, 0x102 or 0x1000. A result of 0x1000 then
 * gets 0x8000 or 0x100000 (by D_8009FDEC +0x80 and D_800A945C +6). Any other gets 0x40000, 0x1000000 or 0x2000000 by
 * rule flags 0x40, 0x100 and 0x10, or else one bit for how it ended: the nine values of D_801500E0 are shuffled,
 * followed by 6, and the first that D_800A9950's flags allow is taken (values 0 to 5 each need a flag and give 0x800,
 * 0x2000, 0x10000, 0x80000, 0x4000 or 0x20000; any other value gives 0x800 in game mode 3, else turns the result into
 * 0x1000). Then it writes a random time (D_801500C4[D_8009FDEC +0x80] minutes in all for a result with 0x8800, else
 * less) to D_8009FDEC +6 and +7 and the first row of D_800A8458 +0x68, random numbers into D_8009FDEC's tables, and,
 * with D_800A9950 bit 0x200, bits 0x10000000 and 0x8000000 when entrants 2 and 3 are not the value 0x1F of entrants
 * 0 and 1 (wrestlerMoveValue, func_8000AD94). With rule flag 0x200 it also calls func_80137E40_ovl3.
 *
 * Terms:
 *   rule flags   the s32 at D_800A9478 + 0x104.
 *   game mode    func_801091F0_ovl3's answer, the s8 at D_800A9478 + 0x100.
 *
 * Worth knowing:
 *   - What the bits mean is inferred: func_8010B05C_ovl3 reads bits 1, 2, 4, 8, 0x100 and 0x200 of the same word as
 *     the winning side, so 0x201 and 0x102 look like a win for side 0 or side 1 and 0x1000 like a draw; the other
 *     bits like the ways a match ends.
 *   - That value 0x1F is a wrestler's own partner is inferred (func_8013697C_ovl3 reads values 0x1F to 0x22 for
 *     partners).
 *   - The last call, func_801091F0_ovl3(), has its answer dropped.
 *   - Overlay 4 has a variable of its own at 0x801500E0 (inferred: the two overlays are never loaded together).
 */
s32 func_8013843C_ovl3(void) {
    s32 tab[10];
    s32 a;
    s32 b;
    s32 c;
    s32 i;
    s32 j;
    s32 k;
    s32 max;
    s32 n;
    s32 time;

    D_800A10EC = 0;
    if (D_800A9478.unk104 & 0x204) {
        switch (func_80036110() % 4) {
        case 0:
            D_800A10EC = 1;
            break;
        case 1:
            D_800A10EC = 2;
            break;
        case 2:
            D_800A10EC = 4;
            break;
        default:
            D_800A10EC = 8;
            break;
        }
        if (D_800A9478.unk104 & 4) {
            switch (D_800A10EC) {
            case 1:
                if (func_80036110() & 1) {
                    D_800A10EC = 0x20;
                } else {
                    D_800A10EC = 0x40;
                }
                break;
            case 2:
                if (func_80036110() & 1) {
                    D_800A10EC = 0x10;
                } else {
                    D_800A10EC = 0x40;
                }
                break;
            case 4:
                if (func_80036110() & 1) {
                    D_800A10EC = 0x10;
                } else {
                    D_800A10EC = 0x20;
                }
                break;
            default:
                D_800A10EC = 0xF;
                break;
            }
        }
    } else {
        a = 0;
        b = 0;
        c = 0;
        if (func_801091F0_ovl3() == 3 || (D_8009FDEC.unk80 == 0 && D_800A945C.unk6 == 0)) {
            max = 8;
        } else {
            max = 11;
        }
        for (i = 0; i < 7; i++) {
            k = func_80036110() % max;
            if (k < 4) {
                a++;
            } else if (k < 8) {
                b++;
            } else {
                c++;
            }
        }
        if (a >= b && a >= c) {
            D_800A10EC = 0x201;
        } else if (b >= a && b >= c) {
            D_800A10EC = 0x102;
        } else {
            D_800A10EC = 0x1000;
        }
    }
    if (D_800A10EC == 0x1000) {
        if (func_80036110() % 8 < 4) {
            if (D_8009FDEC.unk80 != 0) {
                D_800A10EC |= 0x8000;
            } else if (D_800A945C.unk6 != 0) {
                D_800A10EC |= 0x100000;
            }
        } else {
            if (D_800A945C.unk6 != 0) {
                D_800A10EC |= 0x100000;
            } else if (D_8009FDEC.unk80 != 0) {
                D_800A10EC |= 0x8000;
            }
        }
    } else if (D_800A9478.unk104 & 0x40) {
        D_800A10EC |= 0x40000;
    } else if (D_800A9478.unk104 & 0x100) {
        D_800A10EC |= 0x1000000;
    } else if (D_800A9478.unk104 & 0x10) {
        D_800A10EC |= 0x2000000;
    } else {
        for (i = 0; i < 9; i++) {
            tab[i] = D_801500E0[i];
        }
        for (i = 0; i < 9; i++) {
            a = func_80036110() % 9;
            b = func_80036110() % 9;
            j = tab[a];
            tab[a] = tab[b];
            tab[b] = j;
        }
        tab[9] = 6;
        a = 0;
        for (i = 0; i < 10; i++) {
            switch (tab[i]) {
            case 0:
                if (D_8009FDEC.unk80 != 0 && (D_800A9950 & 0x20000)) {
                    D_800A10EC |= 0x800;
                    a = -1;
                }
                break;
            case 1:
                if (D_800A9950 & 0x10) {
                    D_800A10EC |= 0x2000;
                    a = -1;
                }
                break;
            case 2:
                if (D_800A9950 & 0x1001) {
                    D_800A10EC |= 0x10000;
                    a = -1;
                }
                break;
            case 3:
                if (D_800A945C.unk6 != 0 || (D_800A9950 & 0x400)) {
                    D_800A10EC |= 0x80000;
                    a = -1;
                }
                break;
            case 4:
                if (D_800A9950 & 0x20) {
                    D_800A10EC |= 0x4000;
                    a = -1;
                }
                break;
            case 5:
                if (D_800A9950 & 0x2000) {
                    D_800A10EC |= 0x20000;
                    a = -1;
                }
                break;
            default:
                if (func_801091F0_ovl3() == 3) {
                    D_800A10EC |= 0x800;
                } else {
                    D_800A10EC = 0x1000;
                }
                a = -1;
                break;
            }
            if (a != 0) {
                break;
            }
        }
    }
    n = D_801500C4[D_8009FDEC.unk80] * 60;
    if (D_800A10EC & 0x8800) {
        time = n;
    } else {
        time = func_80036110() % (n - 60) + 60;
    }
    D_800A875C.unk28 = 1;
    D_800A8458.unk68[0].unk4 = -1;
    D_800A8458.unk68[0].unk8 = D_800A10EC;
    D_800A8458.unk68[0].unk0 = D_8009FDEC.unk6 = time / 60;
    D_800A8458.unk68[0].unk2 = D_8009FDEC.unk7 = time % 60;
    for (i = 0; i < 4; i++) {
        D_8009FDEC.unk8[i] = func_80036110() % 255;
        for (j = 0; j < 4; j++) {
            D_8009FDEC.unkC[i][j] = func_80036110() % 60;
            D_8009FDEC.unk2C[i][j] = func_80036110() % 10;
            D_8009FDEC.unk4C[i][j] = func_80036110() % 10;
        }
    }
    if (D_800A9950 & 0x200) {
        if (D_800A4038[2] != 0 && D_800A4038[2] != func_8000AD94(D_800A4038[0], 0x1F)) {
            D_800A10EC |= 0x10000000;
        }
        if (D_800A4038[3] != 0 && D_800A4038[3] != func_8000AD94(D_800A4038[1], 0x1F)) {
            D_800A10EC |= 0x8000000;
        }
    }
    if (D_800A9478.unk104 & 0x200) {
        func_80137E40_ovl3();
    }
    func_801091F0_ovl3();
    return 0;
}
