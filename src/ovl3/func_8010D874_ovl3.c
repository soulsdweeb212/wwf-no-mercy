#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name this overlay 3 variable D_801582C8_ovl3 (it lies where overlay 2 has memory of its
 * own); overlay 3 uses the same name, so both reach one variable. port_decls.h declares it as 24 words, which overlay
 * 1 only copies whole (bcopy, func_800E4420_ovl1 and func_800E43DC_ovl1); this file reads each word's four bytes as
 * a Rule, as the N64 code does, so the bytes are the same on both machines. */
#define D_801582C8 ((Rule *)D_801582C8_ovl3)
#endif

typedef struct {
    s8 unk0;
    s8 unk1;
    s8 unk2;
    s8 unk3;
} Rule;

typedef struct {
    u8 pad0[0x104];
    s32 unk104;
} Game;

typedef struct {
    u8 pad0[0x34];
    s32 unk34;
} Career;

extern Game D_800A9478;
extern Career D_800AA050;
extern s8 D_80158154[6];
#ifdef TARGET_PC
/* PC: D_80158158 is byte 4 of D_80158154 (docs/port.md, "Names inside other objects"). */
#define D_80158158 (D_80158154[4])
#else
extern s8 D_80158158;
#endif
extern s8 D_80158298;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_801582C8_ovl3 (as 24 words) */
extern Rule D_801582C8[24];
#endif
extern Rule *D_8015B928;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801091F0_ovl3 */
s32 func_801091F0_ovl3(void);
#endif
void func_800E4420_ovl1(void);

/* func_8010D874_ovl3 - name: resetMatchChoices(how)
 *
 * how 3 or more: clears the menus' six choices D_80158154 (with how 4, choice 3 becomes 0) and D_800AA050 + 0x34;
 * how 0: loads the saved defaults (func_800E4420_ovl1); how 1 or 2: picks the row of defaults D_801582C8[i] (into
 * D_8015B928) for the game mode and rule flags, then goes on as its code does.
 *
 * Terms:
 *   game mode   func_801091F0_ovl3's answer, the s8 at +0x100 of the match settings D_800A9478.
 *   rule flags  the s32 at D_800A9478 + 0x104; bit 1 (2) is read as two slots a side, a team match (inferred).
 */
void func_8010D874_ovl3(s32 arg0) {
    s32 i;
    s32 flags;

    if (arg0 >= 3) {
        D_800AA050.unk34 = -1;
        for (i = 0; i < 6; i++) {
            if ((i == 3) & (arg0 == 4)) {
                D_80158154[i] = 0;
            } else {
                D_80158154[i] = -1;
            }
        }
        D_80158158 = -2;
    } else {
        if (arg0 == 0) {
            func_800E4420_ovl1();
        } else {
            flags = D_800A9478.unk104;
            i = -1;
            switch (func_801091F0_ovl3()) {
            case 0:
                if (flags & 0x10) {
                    i = 4;
                } else if (flags & 1) {
                    i = 0;
                } else if (flags & 2) {
                    i = 1;
                } else if (flags & 4) {
                    i = 2;
                } else {
                    i = 3;
                }
                break;
            case 1:
                if (flags & 0x20000) {
                    i = 5;
                } else if (flags & 0x10000) {
                    i = 7;
                } else {
                    i = 6;
                }
                break;
            case 3:
                if (flags & 0x10) {
                    i = 10;
                } else if (flags & 1) {
                    i = (flags & 0x40) ? 11 : 8;
                } else {
                    i = (flags & 0x40) ? 12 : 9;
                }
                break;
            case 5:
                if (flags & 1) {
                    i = 16;
                } else if (flags & 2) {
                    i = 17;
                } else if (flags & 4) {
                    i = 18;
                } else {
                    i = 19;
                }
                break;
            case 4:
                if (flags & 1) {
                    i = 13;
                } else if (flags & 4) {
                    i = 14;
                } else {
                    i = 15;
                }
                break;
            case 6:
                if (flags & 1) {
                    i = 20;
                } else if (flags & 2) {
                    i = 21;
                } else if (flags & 4) {
                    i = 22;
                } else {
                    i = 23;
                }
                break;
            case 2:
                break;
            }
            if (i >= 0) {
                D_80158298 = i;
                D_8015B928 = &D_801582C8[i];
            }
        }
        for (i = 0; i < 6; i++) {
            if ((i == 2) & (arg0 == 2)) {
                continue;
            }
            if (i == 4) {
                D_80158158 = -2;
            } else {
                D_80158154[i] = -1;
            }
        }
    }
}
