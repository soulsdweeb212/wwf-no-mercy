#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif

typedef struct {
    u8 pad0[0x10C];
    s16 unk10C;
    s16 unk10E;
} Game;

#ifndef TARGET_PC /* on PC, port_decls.h declares D_80158360, the screens (MenuScreen) */
typedef struct {
    u8 pad0[4];
    s16 unk4;
    u8 pad6[6];
    s16 unkC;
    u8 padE[0x12A];
} Menu;
#endif

extern s16 D_800457A4;
extern s32 D_80147F20;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80158360 */
extern Menu D_80158360[];
#endif
extern Game D_800A9478;
s32 func_80036110(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000AE38 */
s32 func_8000AE38(s32);
#endif
s32 func_8000ADFC(s32);
s32 func_801371EC_ovl3(s32);
s32 func_801373E4_ovl3(s32);
s32 func_801370FC_ovl3(s32);
s32 func_8010A908_ovl3(s32);
s32 func_80137064_ovl3(s32);
s32 func_80137318_ovl3(s32, s32);

/* func_8010A9E8_ovl3 - name: pickRandomWrestler()
 *
 * Picks a wrestler at random (func_80036110() % 65, its id by func_8000AE38) until one of a kind below 0xC passes the
 * five tests func_801371EC_ovl3, func_801373E4_ovl3, func_801370FC_ovl3, func_8010A908_ovl3 and func_80137064_ovl3
 * (inferred: the wrestler is open and may be chosen), sets D_800A9478 + 0x10C to his place in his kind's list
 * (func_80137318_ovl3) and + 0x10E to his kind, and returns the screen to show: the other of 0x1A and 0x1B when the
 * kind changed (both lists start from the top, the current at entry 0xA), else the current one at his place.
 *
 * Terms:
 *   screen  one of the menus' 0x2B screens, each with a 0x138-byte menu record in D_80158360; D_800457A4 is the one
 *           shown.
 *   entry   one of a menu record's 0x88-byte entries (the record's +0x14 points to them): +0x4A its flags (bit 0 hides
 *           it), +0x60 what it shows.
 */
s32 func_8010A9E8_ovl3(void) {
    s32 r = D_800457A4;
    s32 id;
    s32 kind;
    s32 n;

    for (;;) {
        id = func_8000AE38(func_80036110() % 65);
        if (id > 0) {
            kind = func_8000ADFC(id);
            if (kind < 0xC && func_801371EC_ovl3(kind) != 0 && func_801373E4_ovl3(id) != 0 && func_801370FC_ovl3(id) != 0
                && func_8010A908_ovl3(id) >= 0 && func_80137064_ovl3(id) != 0) {
                break;
            }
        }
    }
    n = func_80137318_ovl3(kind, id);
    D_800A9478.unk10C = n;
    if (kind != D_800A9478.unk10E) {
        r = (D_800457A4 == 0x1A) ? 0x1B : 0x1A;
        D_80158360[D_800457A4].unkC = 0;
        D_80158360[r].unkC = 0;
        D_80158360[D_800457A4].unk4 = 0xA;
    } else {
        D_80158360[D_800457A4].unk4 = n;
    }
    D_80147F20 = 0;
    D_800A9478.unk10E = kind;
    return r;
}
