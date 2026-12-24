#include "common.h"

#ifdef TARGET_PC
/* PC: the screens and their entries are port_decls.h's MenuScreen and MenuEntry. */
typedef MenuEntry Part;
typedef MenuScreen Menu;
#else
typedef struct {
    u8 pad0[0x4A];
    u16 unk4A;
    u8 pad4C[0x16];
    u16 unk62;
    u8 pad64[0x24];
} Part;

typedef struct {
    s32 unk0;
    s16 unk4;
    u8 pad6[0xE];
    Part *unk14;
} Menu;
#endif

typedef struct {
    u8 pad0[0x10C];
    s16 unk10C;
    s16 unk10E;
} Game;

extern Game D_800A9478;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_801091F0_ovl3 */
s32 func_801091F0_ovl3(void);
#endif
s32 func_8010BF14_ovl3(s32);
s32 func_8010C650_ovl3(s32);
s32 func_801371EC_ovl3(s32);

/* item k of the 3 by 3 page can be chosen */
#define CAN_CHOOSE(k) (!(menu->unk14[k].unk4A & 0xF) && func_8010BF14_ovl3(menu->unk14[k].unk62) == 0)

/* func_8010BF54_ovl3 - name: moveInWrestlerGrid(screen, buttons)
 *
 * Moves the choice on a wrestler list screen (a grid of three columns, entries 0 to 8, with 10 and 11 beside it) by
 * the D-pad bits in buttons: up and down by rows, left and right by columns, skipping entries that cannot be chosen
 * (the file's CAN_CHOOSE: flags +0x4A & 0xF clear and func_8010BF14_ovl3 of the entry's +0x62 is 0), and leaving the
 * grid to entry 10 on the left or 11 on the right (on the right also turning to the next
 * kind of wrestlers, D_800A9478 + 0x10E, except in game mode 12). Returns the new entry.
 *
 * Terms:
 *   game mode  func_801091F0_ovl3's answer, the s8 at +0x100 of the match settings D_800A9478.
 *   entry      one of a menu record's 0x88-byte entries (the record's +0x14 points to them): +0x4A its flags (bit 0
 *              hides it), +0x60 what it shows.
 */
s32 func_8010BF54_ovl3(Menu *menu, s32 btn) {
    s32 n = menu->unk4;
    s32 i;
    s32 j;
    s32 k;
    s32 m; /* separate from j: decides how the copy k = j is treated */
    s32 found;

    do {
        if (btn & 0x800) {
            if (n < 3) {
                for (i = 2; i >= 0; i--) {
                    if (i == 0) {
                        for (j = 8; j >= 3; j--) {
                            k = j;
                            if (CAN_CHOOSE(k)) {
                                n = k;
                                break;
                            }
                        }
                    } else {
                        k = n + i * 3;
                        if (CAN_CHOOSE(k)) {
                            n = k;
                            break;
                        }
                    }
                }
            } else {
                for (i = 1; i < 3; i++) {
                    k = n - i * 3;
                    if (k >= 0 && CAN_CHOOSE(k)) {
                        n = k;
                        break;
                    }
                }
                if (n != menu->unk4) {
                    break;
                }
                if (n >= 6) {
                    for (i = 3; i < 6; i++) {
                        if (CAN_CHOOSE(i)) {
                            n = i;
                            break;
                        }
                    }
                    if (n != menu->unk4) {
                        break;
                    }
                    for (i = 0; i < 3; i++) {
                        if (CAN_CHOOSE(i)) {
                            n = i;
                            break;
                        }
                    }
                } else if (n >= 3) {
                    for (i = 0; i < 3; i++) {
                        if (CAN_CHOOSE(i)) {
                            n = i;
                            break;
                        }
                    }
                    if (n != menu->unk4) {
                        break;
                    }
                    for (i = 6; i < 9; i++) {
                        if (CAN_CHOOSE(i)) {
                            n = i;
                            break;
                        }
                    }
                }
            }
        } else if (btn & 0x400) {
            if (n >= 6) {
                k = n % 3;
                if (CAN_CHOOSE(k)) {
                    n = k;
                } else {
                    for (i = 0; i < 2; i++) {
                        for (j = 0; j < 3; j++) {
                            k = i * 3 + j;
                            if (CAN_CHOOSE(k)) {
                                n = k;
                                break;
                            }
                        }
                        if (n != menu->unk4) {
                            break;
                        }
                    }
                }
            } else {
                for (i = n + 3; i >= n; i--) {
                    if (i / 3 > n / 3 && CAN_CHOOSE(i)) {
                        n = i;
                        break;
                    }
                }
                if (n != menu->unk4) {
                    break;
                }
                if (n < 6) {
                    if (n < 3) {
                        i = n + 6;
                        if (CAN_CHOOSE(i)) {
                            n = i;
                            break;
                        }
                        for (i = 6; i < 9; i++) {
                            if (CAN_CHOOSE(i)) {
                                n = i;
                                break;
                            }
                        }
                    } else {
                        i = n - 3;
                        if (CAN_CHOOSE(i)) {
                            n = i;
                            break;
                        }
                        for (i = 0; i < 3; i++) {
                            if (CAN_CHOOSE(i)) {
                                n = i;
                                break;
                            }
                        }
                    }
                }
            }
        } else if (btn & 0x200) {
            if (n % 3 == 0) {
                D_800A9478.unk10C = n + 2;
                n = 10;
            } else {
                n--;
            }
        } else if (btn & 0x100) {
            found = 0;
            for (i = n % 3, m = 1; i < 2; i++, m++) {
                k = n + m;
                if (CAN_CHOOSE(k)) {
                    found++;
                    break;
                }
            }
            if (found != 0) {
                n++;
            } else {
                D_800A9478.unk10C = n / 3 * 3;
                n = 11;
                if (func_801091F0_ovl3() != 12) {
                    k = D_800A9478.unk10E;
                    do {
                        k++;
                        if (k >= 12) {
                            k = 0;
                        }
                    } while (func_801371EC_ovl3(k) == 0);
                    m = func_8010C650_ovl3(k);
                    if (m < D_800A9478.unk10C) {
                        D_800A9478.unk10C = m / 3 * 3;
                    }
                }
            }
        }
    } while (menu->unk4 != n && !CAN_CHOOSE(n));
    return n;
}
