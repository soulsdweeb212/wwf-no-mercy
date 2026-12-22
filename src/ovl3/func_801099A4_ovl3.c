#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif

typedef struct {
    u8 pad0[0x112];
    s16 unk112;
    s16 unk114;
    s16 unk116;
    s16 unk118;
    s16 unk11A;
    s16 unk11C;
    s16 unk11E;
    s16 unk120;
} Game;

#ifdef TARGET_PC
/* PC: the screens and their entries are port_decls.h's MenuScreen and MenuEntry, and port_decls.h declares
 * D_80158360. */
typedef MenuEntry Part;
typedef MenuScreen Menu;
#else
typedef struct {
    u8 pad0[0x40];
    f32 unk40;
    f32 unk44;
    u8 pad48[0x18];
    u16 unk60;
    s16 unk62;
    u8 pad64[0x24];
} Part;

typedef struct {
    u8 pad0[0x14];
    Part *unk14;
    u8 pad18[0x120];
} Menu;
#endif

extern Game D_800A9478;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80158360 */
extern Menu D_80158360[];
#endif
void func_801097E8_ovl3(s32 lo, s32 hi, s16 *pos, s16 *speed);

s32 func_801099A4_ovl3(void) {
    Menu *m = &D_80158360[10];
    Part *p = m->unk14;
    s32 lo;
    s32 hi;
    s32 i;
    s32 sx;
    s32 sy;
    s32 col;
    s32 row;

    if (D_800A9478.unk112 >= 9) {
        if (D_800A9478.unk116 >= 0x10 && D_800A9478.unk118 >= 0x10) {
            hi = -0x10;
            lo = -0x10;
        } else {
            lo = -5;
            hi = -2;
        }
        sx = D_800A9478.unk11E;
        sy = D_800A9478.unk120;
        if (D_800A9478.unk116 >= 0) {
            func_801097E8_ovl3((D_800A9478.unk116 + lo) * 14, (D_800A9478.unk116 + hi) * 14, &D_800A9478.unk11C, &D_800A9478.unk120);
            if (D_800A9478.unk120 == 0) {
                D_800A9478.unk11C -= D_800A9478.unk11C % 14;
            }
        }
        if (D_800A9478.unk118 >= 0) {
            func_801097E8_ovl3((D_800A9478.unk118 + lo) * 14, (D_800A9478.unk118 + hi) * 14, &D_800A9478.unk11A, &D_800A9478.unk11E);
            if (D_800A9478.unk11E == 0) {
                D_800A9478.unk11A -= D_800A9478.unk11A % 14;
            }
        }
        if (D_800A9478.unk11C < 0) {
            D_800A9478.unk11C = 0;
            D_800A9478.unk120 = 0;
        } else if (D_800A9478.unk11C > (D_800A9478.unk112 - 8) * 14) {
            D_800A9478.unk11C = (D_800A9478.unk112 - 8) * 14;
            D_800A9478.unk120 = 0;
        }
        if (D_800A9478.unk11A < 0) {
            D_800A9478.unk11A = 0;
            D_800A9478.unk11E = 0;
        } else if (D_800A9478.unk11A > (D_800A9478.unk112 - 8) * 14) {
            D_800A9478.unk11A = (D_800A9478.unk112 - 8) * 14;
            D_800A9478.unk11E = 0;
        }
        row = (s16)(D_800A9478.unk11C / 14);
        col = (s16)(D_800A9478.unk11A / 14);
        m->unk14[19].unk60 = row + 0xC00;
        if (sx == 0 && D_800A9478.unk11E == 0 && sy == 0 && D_800A9478.unk120 == 0) {
            return 0;
        }
        p->unk40 = 26.0 - (s16)(D_800A9478.unk11A % 14);
        p->unk44 = 28.0 - (s16)(D_800A9478.unk11C % 14);
        p[18].unk40 = -30.0 - D_800A9478.unk11A;
        p[17].unk44 = -28.0 - D_800A9478.unk11C;
        p->unk62 = (row << 4) | col;
        p[18].unk62 = col;
        if (D_800A9478.unk11E != 0) {
            p[18].unk62 = col | 0x8000;
        }
        p[17].unk62 = row;
        if (D_800A9478.unk120 != 0) {
            p[17].unk62 = row | 0x8000;
        }
        for (i = 0; i < D_800A9478.unk112; i++) {
            p[i + 1].unk44 = i * 14 + -21.0 - D_800A9478.unk11C;
            if (D_800A9478.unk120 != 0 ? (i < row - 1 || i > row + 8) : (i < row || i > row + 7)) {
                p[i + 1].unk62 = 1;
            } else {
                p[i + 1].unk62 = 0;
            }
        }
        if (D_800A9478.unk120 != 0 || D_800A9478.unk11E != 0) {
            p->unk62 |= 0x8000;
            return -1;
        }
    }
    return 0;
}
