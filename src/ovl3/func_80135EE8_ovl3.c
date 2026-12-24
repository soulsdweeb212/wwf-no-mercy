#include "common.h"

typedef struct {
    u8 pad0[0x104];
    s32 unk104;
} Game;

typedef struct {
    u8 pad0[6];
    u8 unk6;
    u8 pad7[10];
    u8 unk11;
} S800A945C;

typedef struct {
    u8 pad0[0x70];
    s32 unk70[4];
    u8 pad80[0x2408];
    s32 unk2488;
} S800A5FB8;

#ifdef TARGET_PC
/* PC: the twelve bytes at +0x70 of D_800A9FD4 are port_decls.h's D_800AA044 (u8 [12]), a variable of its own;
 * this view of them keeps the N64 names of the fields (below). */
typedef struct {
    u8 unk70;
    u8 unk71;
    u8 unk72;
    u8 unk73;
    u8 unk74;
    u8 unk75;
    u8 unk76;
    u8 unk77;
    u8 unk78;
    u8 unk79;
    u8 unk7A;
    u8 unk7B;
} S800AA044;
#else
typedef struct {
    u8 pad0[0x71];
    u8 unk71;
    u8 unk72;
    u8 unk73;
    u8 unk74;
    u8 unk75;
    u8 unk76;
    u8 unk77;
    u8 unk78;
    u8 unk79;
    u8 unk7A;
    u8 unk7B;
} S800A9FD4;
#endif

typedef struct {
    u8 pad0[0x80];
    u8 unk80;
} S8009FDEC;

typedef struct {
    u8 pad0[0x28];
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
} S800AA050;

typedef struct {
    u8 pad0[0xC];
    u8 unkC;
    u8 unkD;
} S800A10E4;

typedef struct {
    u8 pad0[0xD0];
    u8 unkD0;
} S800BD4D0;

typedef struct {
    s32 unk0;
    s32 unk4;
} S80091C84;

typedef struct {
    u8 unk0;
    u8 unk1;
} S800A946E;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_801091F0_ovl3 */
s32 func_801091F0_ovl3(void);
#endif
s32 func_80036110(void);
extern Game D_800A9478;
extern u8 D_800BD929; /* D_800BD900 + 0x29 */
extern S800A945C D_800A945C;
extern S800A5FB8 D_800A5FB8;
#ifdef TARGET_PC
/* PC: the view of D_800AA044's twelve bytes (above). */
#define D_800A9FD4 (*(S800AA044 *)D_800AA044)
#else
extern S800A9FD4 D_800A9FD4;
#endif
extern S8009FDEC D_8009FDEC;
extern S800AA050 D_800AA050;
extern S800A10E4 D_800A10E4;
#ifdef TARGET_PC
/* PC: the fields of D_800BD4D0 that this file uses lie behind its 0xD0 bytes: D_800BD5A0 (+0xD0) is a variable of its own. */
extern u8 D_800BD5A0;
#else
extern S800BD4D0 D_800BD4D0;
#endif
#ifdef TARGET_PC
/* PC: port_decls.h declares D_80091C84 a TextSlot * (8 bytes here); the s32 that this file reads at its +4 is the
 * next variable, D_80091C88, which func_800E3960_ovl1 and func_801326E0_ovl3 name. */
extern s32 D_80091C88;
#else
extern S80091C84 D_80091C84;
#endif
extern S800A946E D_800A946E;
extern s32 D_80097EC0;
extern s32 D_800A9950;
extern s32 D_800A4038[];
extern u16 D_801064C4;
extern u8 D_801500BC[];
extern u8 D_801500CC[];

/* func_80135EE8_ovl3 - name: setMatchFlags()
 *
 * Turns the rule flags and the game mode into the match's flags: D_80097EC0 (the run record's +0, the game mode's
 * flags that overlay 4 tests), D_800A9950, D_800BD929 and D_800A5FB8 +0x2488 (inferred: the kind of match).
 *
 * Terms:
 *   game mode   func_801091F0_ovl3's answer, the s8 at +0x100 of the match settings D_800A9478.
 *   rule flags  the s32 at D_800A9478 + 0x104; bit 1 (2) is read as two slots a side, a team match (inferred).
 *
 * Worth knowing:
 *   - In game mode 3 it reads the s32 after D_80091C84 (D_80091C88), which the C names D_80091C84.unk4.
 */
void func_80135EE8_ovl3(void) {
    s32 mode;

    D_80097EC0 = 0;
    D_800A9950 = 0;
    D_800BD929 = 0;
    D_800A945C.unk6 = 0;
    mode = func_801091F0_ovl3();
    if (D_800A9478.unk104 & 0x80) {
        D_80097EC0 |= 0x80000;
        if (D_800A9478.unk104 & 1) {
            D_80097EC0 |= 0x1400;
        } else if (D_800A9478.unk104 & 4) {
            D_80097EC0 |= 0x8800;
        } else if (D_800A9478.unk104 & 8) {
            D_80097EC0 |= 0x20840;
        }
    } else if (D_800A9478.unk104 & 0x40) {
        D_80097EC0 |= 0x100000;
        if (D_800A9478.unk104 & 0xA) {
            if (D_800A9478.unk104 & 2) {
                D_80097EC0 |= 0x20C0;
            } else {
                D_80097EC0 |= 0x20040;
            }
            D_800BD929 = 0;
            D_800A9950 |= 0x40;
        } else if (D_800A9478.unk104 & 1) {
            D_80097EC0 |= 0x1000;
        } else if (D_800A9478.unk104 & 4) {
            D_80097EC0 |= 0x8000;
        }
    } else {
        if (D_800A9478.unk104 & 0x100) {
            D_800A9950 |= 0x80000;
        }
        if (D_800A9478.unk104 & 2) {
            D_800A5FB8.unk2488 = 1;
            D_80097EC0 |= 0x20C0;
            D_800BD929 = D_801500CC[D_800A9FD4.unk7A];
            if (D_800A9FD4.unk7A == 5) {
                D_800A9950 |= 0x40;
            }
        } else if (D_800A9478.unk104 & 1) {
            D_800A5FB8.unk2488 = 0;
            D_80097EC0 |= 0x1000;
            if (D_800A9FD4.unk79 == 0) {
                D_800A9950 |= 0x200;
            }
        } else if (D_800A9478.unk104 & 4) {
            D_800A5FB8.unk2488 = 2;
            D_80097EC0 |= 0x8000;
        } else if (D_800A9478.unk104 & 8) {
            D_800A5FB8.unk2488 = 3;
            D_80097EC0 |= 0x20040;
        } else if (D_800A9478.unk104 & 0x10) {
            D_800A5FB8.unk2488 = 4;
            D_80097EC0 |= 0x11000;
        } else if (D_800A9478.unk104 & 0x100) {
            D_800A5FB8.unk2488 = 7;
            D_80097EC0 |= 0x40000;
        } else if (D_800A9478.unk104 & 0x200) {
            D_80097EC0 |= 0x4000;
            if (D_800A9FD4.unk7B == 0) {
                D_800A9950 |= 0x40000;
            }
        } else if (D_800A9478.unk104 & 0x20) {
            D_80097EC0 |= 0x4000;
            D_800A9950 |= 0x100000;
        }
    }
    if (D_800A5FB8.unk70[0] <= 0 && D_800A4038[0] != -1) {
        D_80097EC0 |= 1;
    }
    if (D_800A5FB8.unk70[1] <= 0 && D_800A4038[1] != -1) {
        D_80097EC0 |= 2;
    }
    if (D_800A5FB8.unk70[2] <= 0 && D_800A4038[2] != -1) {
        D_80097EC0 |= 4;
    }
    if (D_800A5FB8.unk70[3] <= 0 && D_800A4038[3] != -1) {
        D_80097EC0 |= 8;
    }
    if (D_800A9478.unk104 & 2) {
        if (D_800A5FB8.unk70[0] == D_800A5FB8.unk70[1] && !(D_80097EC0 & 2)) {
            D_80097EC0 |= 2;
        }
        if (D_800A5FB8.unk70[2] == D_800A5FB8.unk70[3] && !(D_80097EC0 & 8)) {
            D_80097EC0 |= 8;
        }
    }
    if (D_800A9478.unk104 & 8) {
        if (D_800A5FB8.unk70[0] == D_800A5FB8.unk70[1] && !(D_80097EC0 & 2)) {
            D_80097EC0 |= 2;
        }
    }
    if (D_800A9478.unk104 & 0x50) {
        if (D_800A9FD4.unk78 == 0) {
            D_800A9950 |= 0x800;
        }
    } else {
        if (D_800A9FD4.unk76 == 0) {
            D_800A9950 |= 2;
        }
        if (D_800A9FD4.unk73 == 0) {
            D_800A9950 |= 0x20;
        }
        if (D_800A9FD4.unk75 == 0) {
            D_800A9950 |= 1;
        }
        if (D_800A9FD4.unk77 == 0) {
            D_800A9950 |= 0x2000;
        }
        if (D_800A9FD4.unk74 == 0) {
            D_800A9950 |= 0x10;
        }
        if (D_800A9FD4.unk78 == 0) {
            D_800A9950 |= 0x800;
        }
        if (!(D_800A9478.unk104 & 0x100) && D_800A9FD4.unk78 == 1) {
            D_800A9950 |= 0x1800;
        }
    }
    if (D_800A9478.unk104 & 0x220) {
        D_8009FDEC.unk80 = 0;
    } else {
        D_8009FDEC.unk80 = D_801500BC[D_800A9FD4.unk71];
    }
    if (D_800A9478.unk104 & 0x50) {
        D_800A945C.unk6 = 0;
    } else if (D_800A9478.unk104 & 0x220) {
        if (D_800A9FD4.unk72 == 0) {
            D_800A9950 |= 0x400;
        } else if (D_800A9FD4.unk72 == 1) {
            D_800A9950 |= 0x4000;
        }
        D_800A945C.unk6 = 0;
    } else {
        switch (D_800A9FD4.unk72) {
        case 0:
            D_800A945C.unk6 = 1;
            break;
        case 1:
            D_800A945C.unk6 = 2;
            break;
        case 2:
            D_800A945C.unk6 = 0;
            D_800A9950 |= 0x4000;
            break;
        default:
            D_800A945C.unk6 = 0;
            break;
        }
    }
    if (D_800A9478.unk104 & 8) {
        D_800BD929 = 0;
        D_800A9950 |= 0x40;
    }
    if (mode == 8) {
        D_80097EC0 |= 0x400000;
        if (D_801064C4 & 1) {
            D_800A9950 |= 0x200000;
        }
        if (D_801064C4 & 2) {
            D_800A9950 |= 0x200;
        }
    } else if (mode != 2) {
        if (mode == 3) {
#ifdef TARGET_PC
            /* PC: D_80091C84.unk4 is D_80091C88 (see above). */
            s32 n = D_80091C88;
#else
            s32 n = D_80091C84.unk4;
#endif

#ifdef TARGET_PC
            /* PC: the fields behind D_800BD4D0's 0xD0 bytes are variables of their own (see above). */
            D_800BD5A0 = n;
#else
            D_800BD4D0.unkD0 = n;
#endif
            D_800A10E4.unkD = n;
        } else {
            s32 n;

            if (D_800A946E.unk1 >= 10) {
                D_800A946E.unk1 = 0;
            }
            n = D_800A946E.unk1;
#ifdef TARGET_PC
            /* PC: as above. */
            D_800BD5A0 = n;
#else
            D_800BD4D0.unkD0 = n;
#endif
            D_800AA050.unk28 = D_800AA050.unk2C;
            D_800A10E4.unkD = n;
        }
    }
    if (D_800AA050.unk34 >= 0) {
        D_80097EC0 |= 0x1000000;
    }
    if (D_800A945C.unk11 == 0) {
        D_800A10E4.unkC = func_80036110() % 6 + 1;
    } else {
        D_800A10E4.unkC = 0;
    }
}
