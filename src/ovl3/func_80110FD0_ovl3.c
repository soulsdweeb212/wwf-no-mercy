#include "common.h"

typedef struct {
    s16 unk0[9][2];
    s16 unk24;
    u8 pad26[0x12];
} Row;

typedef struct {
    u8 pad0[0x104];
    s32 unk104;
    u8 pad108[6];
    s16 unk10E;
    u8 pad110[0x14];
#ifdef TARGET_PC
    /* PC: port_decls.h's MatchRules.chosenRow: which row, as a number (MATCH_ROW_MAIN, MATCH_ROW_OVL3). */
    s32 unk124;
#else
    Row *unk124;
#endif
} Game;

extern Game D_800A9478;

typedef struct {
    u8 pad0[0x34];
    s32 unk34;
} Career;

extern Career D_800AA050;
extern Row D_800A9990[];
extern Row D_8015B828[];
extern s32 D_8015B80C;
extern u16 D_800457A4;
extern s32 D_80147F20;

s32 func_801371EC_ovl3(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801091F0_ovl3 */
s32 func_801091F0_ovl3(void);
#endif
void func_80110F58_ovl3(s32);
void func_80137714_ovl3(s32);
void func_80109264_ovl3(void);
void func_80110DF4_ovl3(s32);
void func_80109324_ovl3(s32);

/* func_80110FD0_ovl3 - name: enterMatchSetup(screen, checkCareer)
 *
 * Gets the match settings ready for screen. It moves D_800A9478 +0x10E on (0 to 11) to the first value that
 * func_801371EC_ovl3 accepts, and points D_800A9478 +0x124 at a row of 0x38 bytes: D_8015B828[screen - 0x1A] in game
 * mode 0xC (and sets D_8015B80C to 0x83), else D_800A9990[+0x10E]. Then func_80137714_ovl3(screen), and outside screens
 * 0x1A and 0x1B D_80147F20 = 0. With checkCareer it clears D_800AA050 +0x34 (to -1) when it does not fit the rule
 * flags, and calls func_80109264_ovl3 when it is -1, func_80110DF4_ovl3(1) when not. Last func_80109324_ovl3
 * (D_80147F20).
 *
 * Worth knowing:
 *   - Overlay 1's func_800E8F74_ovl1 calls it with (0x1A, 1).
 *   - D_800A9478 +0x124 holds an address in a 32-bit field.
 */
void func_80110FD0_ovl3(s32 arg0, s32 arg1) {
    while (func_801371EC_ovl3(D_800A9478.unk10E) == 0) {
        if (++D_800A9478.unk10E >= 0xC) {
            D_800A9478.unk10E = 0;
        }
    }
    if (func_801091F0_ovl3() == 0xC) {
        func_80110F58_ovl3(arg0 - 0x1A);
#ifdef TARGET_PC
        /* PC: the chosen row is kept as a number: row n of D_8015B828 is MATCH_ROW_OVL3 + n (port_decls.h). */
        D_800A9478.unk124 = MATCH_ROW_OVL3 + (arg0 - 0x1A);
#else
        D_800A9478.unk124 = &D_8015B828[arg0 - 0x1A];
#endif
        D_8015B80C = 0x83;
    } else {
#ifdef TARGET_PC
        /* PC: the chosen row is kept as a number: row n of D_800A9990 is MATCH_ROW_MAIN + n (port_decls.h). */
        D_800A9478.unk124 = MATCH_ROW_MAIN + D_800A9478.unk10E;
#else
        D_800A9478.unk124 = &D_800A9990[D_800A9478.unk10E];
#endif
    }
    func_80137714_ovl3(arg0);
    if (D_800457A4 != 0x1A && D_800457A4 != 0x1B) {
        D_80147F20 = 0;
    }
    if (arg1 != 0) {
        Career *q = &D_800AA050;
        s32 flags = D_800A9478.unk104;
        if (q->unk34 >= 0) {
            if (flags & 2) {
                if (q->unk34 != 1) {
                    q->unk34 = -1;
                }
            } else {
                if (q->unk34 == 1) {
                    q->unk34 = -1;
                }
            }
        }
        if (D_800AA050.unk34 == -1) {
            func_80109264_ovl3();
        } else {
            func_80110DF4_ovl3(1);
        }
    }
    func_80109324_ovl3(D_80147F20);
}
