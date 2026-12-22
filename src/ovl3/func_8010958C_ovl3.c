#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif

typedef struct {
    u8 pad0[0x38];
} Rec;

typedef struct {
    u8 pad0[0x104];
    s32 unk104;
    u8 pad108[6];
    s16 unk10E;
    s16 unk110;
    s16 unk112;
    s16 unk114;
    s16 unk116;
    s16 unk118;
    s16 unk11A;
    s16 unk11C;
    s16 unk11E;
    s32 unk120;
#ifdef TARGET_PC
    /* PC: port_decls.h's MatchRules.chosenRow: which row, as a number (MATCH_ROW_MAIN, MATCH_ROW_OVL3). */
    s32 unk124;
#else
    Rec *unk124;
#endif
} Game;

#ifdef TARGET_PC
/* PC: the screens are port_decls.h's MenuScreen, and port_decls.h declares D_80158360. */
typedef MenuScreen Menu;
#else
typedef struct {
    u8 pad0[0xC];
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    u8 pad14[0x124];
} Menu;
#endif

extern Game D_800A9478;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80158360 */
extern Menu D_80158360[];
#endif
extern Rec D_800A9990[];
extern s16 D_800457A4;
extern s32 D_80147F20;
s32 func_801371EC_ovl3(s32);
void func_80109324_ovl3(s32);

s32 func_8010958C_ovl3(s32 arg0) {
    s32 r = D_800457A4;

    D_800A9478.unk11E = 0;
    do {
        if (arg0 < 0) {
            D_800A9478.unk10E--;
            if (D_800A9478.unk10E < 0) {
                D_800A9478.unk10E = 0xB;
            }
        } else {
            D_800A9478.unk10E++;
            if (D_800A9478.unk10E >= 0xC) {
                D_800A9478.unk10E = 0;
            }
        }
    } while (func_801371EC_ovl3(D_800A9478.unk10E) == 0);
#ifdef TARGET_PC
    /* PC: the chosen row is kept as a number: row n of D_800A9990 is MATCH_ROW_MAIN + n (port_decls.h). */
    D_800A9478.unk124 = MATCH_ROW_MAIN + D_800A9478.unk10E;
#else
    D_800A9478.unk124 = &D_800A9990[D_800A9478.unk10E];
#endif
    if (arg0 == 1 || arg0 == -1) {
        D_800A9478.unk11A = arg0 * 0x60;
        r = (D_800457A4 == 0x1A) ? 0x1B : 0x1A;
        D_80158360[r].unkC = 0;
        D_80158360[D_800457A4].unkC = D_800A9478.unk11A;
        D_80158360[r].unkE = D_80158360[r].unk12 = D_80158360[D_800457A4].unkE = D_80158360[D_800457A4].unk12 = 0;
        func_80109324_ovl3(D_80147F20);
    }
    return r;
}
