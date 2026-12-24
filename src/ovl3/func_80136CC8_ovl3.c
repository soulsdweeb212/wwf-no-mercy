#include "common.h"

typedef struct {
    u8 pad0[0x114];
} E80097FE0;

typedef struct {
    u8 pad0[0x104];
    s32 unk104;
} S800A9478;

typedef struct {
    u8 pad0[0x70];
    s32 unk70[4];
} S800A5FB8;

void bzero(void *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801091F0_ovl3 and func_8000BAD8 */
s32 func_801091F0_ovl3(void);
void func_8000BAD8(s32, s32, E80097FE0 *);
#endif
void func_8013697C_ovl3(void);
void func_80135E7C_ovl3(void);
extern E80097FE0 D_80097FE0[];
extern S800A9478 D_800A9478;
extern S800A5FB8 D_800A5FB8;
extern u16 D_800BD4D0[];
extern u8 D_800A9358[];
extern s32 D_800A4038[];
extern s32 D_800A8958[];
extern s32 D_80097EC0;
extern s32 D_800457AC;

/* func_80136CC8_ovl3 - name: loadEntrantRecords()
 *
 * Loads the records of the wrestlers that take part (its own comment): clears the 0x2B20 bytes at D_80097FE0, then by
 * the game mode and the rule flags builds a record (func_8000BAD8) for each entrant, marks the rest of the 101 empty
 * (0xFFFF, 0xFF), and sets the levels (setEntrantLevels).
 *
 * Terms:
 *   game mode   func_801091F0_ovl3's answer, the s8 at +0x100 of the match settings D_800A9478.
 *   rule flags  the s32 at D_800A9478 + 0x104; bit 1 (2) is read as two slots a side, a team match (inferred).
 *
 * Worth knowing:
 *   - Its callers (func_800EF478_ovl1, func_80111158_ovl3) declare it with an s32 parameter, which it does not read.
 */
void func_80136CC8_ovl3(void) {
    E80097FE0 *p = D_80097FE0;
    s32 i;

    bzero(p, 0x2B20);
    if (func_801091F0_ovl3() == 8) {
        for (i = 0; i < D_800457AC; i++, p++) {
            if (D_800BD4D0[i] != 0) {
#ifdef TARGET_PC
                /* PC: func_8000BAD8 takes the record of 0x114 bytes as bytes (port_decls.h). */
                func_8000BAD8(D_800BD4D0[i], D_800A9358[i], p->pad0);
#else
                func_8000BAD8(D_800BD4D0[i], D_800A9358[i], p);
#endif
            }
        }
    } else if (D_800A9478.unk104 & 0x200) {
        for (i = 0; i < D_800457AC; i++, p++) {
#ifdef TARGET_PC
            /* PC: as above */
            func_8000BAD8(D_800BD4D0[i], D_800A9358[i], p->pad0);
#else
            func_8000BAD8(D_800BD4D0[i], D_800A9358[i], p);
#endif
        }
    } else if ((D_800A9478.unk104 & 0x81) == 1) {
        for (i = 0; i < 2; i++, p++) {
            D_800BD4D0[i] = D_800A4038[i];
            D_800A9358[i] = D_800A8958[i];
#ifdef TARGET_PC
            /* PC: as above */
            func_8000BAD8(D_800A4038[i], D_800A8958[i], p->pad0);
#else
            func_8000BAD8(D_800A4038[i], D_800A8958[i], p);
#endif
        }
        D_800A4038[2] = -1;
        D_800A4038[3] = -1;
        func_8013697C_ovl3();
        if (D_800A5FB8.unk70[0] <= 0 && D_800A4038[0] != -1) {
            D_80097EC0 |= 1;
        }
        if (D_800A5FB8.unk70[1] <= 0 && D_800A4038[1] != -1) {
            D_80097EC0 |= 2;
        }
        if (D_800A5FB8.unk70[2] <= 0 && D_800A4038[2] != -1) {
            D_80097EC0 |= 4;
        }
        i = 4;
        if (D_800A5FB8.unk70[3] <= 0 && D_800A4038[3] != -1) {
            D_80097EC0 |= 8;
        }
    } else {
        for (i = 0; i < 4; i++, p++) {
            if (D_800A4038[i] > 0) {
                D_800BD4D0[i] = D_800A4038[i];
                D_800A9358[i] = D_800A8958[i];
#ifdef TARGET_PC
                /* PC: as above */
                func_8000BAD8(D_800A4038[i], D_800A8958[i], p->pad0);
#else
                func_8000BAD8(D_800A4038[i], D_800A8958[i], p);
#endif
            } else {
                D_800BD4D0[i] = 0xFFFF;
                D_800A9358[i] = 0xFF;
            }
        }
    }
    for (; i < 0x65; i++) {
        D_800BD4D0[i] = 0xFFFF;
        D_800A9358[i] = 0xFF;
    }
    func_80135E7C_ovl3();
}
