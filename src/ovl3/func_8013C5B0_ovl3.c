#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h's Stable is the whole 0x38-byte row */
typedef struct {
    u16 unk0;
    u8 pad2[0x36];
} Stable; /* 0x38 */
#endif

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
} Ent; /* 0xA */

#ifdef TARGET_PC
/* PC: D_800A99B4 is no variable of its own: it is the count (+0x24) of row 0 of the stables D_800A9990 (port_decls.h's
 * Stable, 0x38 bytes a row), so this file's D_800A99B4[i].unk0 is D_800A9990[i].count. */
extern Stable D_800A9990[12];
#else
extern Stable D_800A99B4[];
#endif
extern u8 *D_800F6130;
extern Ent *D_800F612C;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000AEC8 and func_8000AEE8 (both return a u16) */
s32 func_8000AEC8(s32, s32);
s32 func_8000AEE8(s32, s32);
#endif
s32 func_80137160_ovl3(s32);

/* func_8013C5B0_ovl3 - name: sortKnownWrestlers(key)
 *
 * Fills D_800F6130 with the numbers of the wrestlers that func_80137160_ovl3 accepts, from the 12 groups of
 * D_800A99B4 (func_8000AEC8 and func_8000AEE8 give a member's id and number), and sorts them, largest first, by the
 * keys of their rows in D_800F612C (0xA bytes a row): key 1 sorts by +6, 2 by +0, 3 by +8, each pass up to key.
 * Returns how many there are.
 */
s32 func_8013C5B0_ovl3(s32 arg0) {
    s32 i;
    s32 j;
    s32 k;
    s32 n;
    s32 x;
    s32 y;
    Ent *a;
    Ent *b;

    for (k = 0; k < 4; k++) {
        if (k == 0) {
            n = 0;
            for (i = 0; i < 12; i++) {
#ifdef TARGET_PC
                /* PC: row i's count, as above. */
                for (j = 0; j < D_800A9990[i].count; j++) {
                    if (func_80137160_ovl3(func_8000AEC8(i, j)) != 0) {
                        D_800F6130[n++] = func_8000AEE8(i, j);
                    }
                }
#else
                for (j = 0; j < D_800A99B4[i].unk0; j++) {
                    if (func_80137160_ovl3(func_8000AEC8(i, j)) != 0) {
                        D_800F6130[n++] = func_8000AEE8(i, j);
                    }
                }
#endif
            }
        } else {
            for (i = n - 2; i >= 0; i--) {
                a = &D_800F612C[D_800F6130[i]];
                for (j = n - 1; j > i; j--) {
                    b = &D_800F612C[D_800F6130[j]];
                    switch (k) {
                    case 1:
                        x = a->unk6;
                        y = b->unk6;
                        break;
                    case 2:
                        x = a->unk0;
                        y = b->unk0;
                        break;
                    case 3:
                        x = a->unk8;
                        y = b->unk8;
                        break;
                    }
                    if (x < y) {
                        x = D_800F6130[j];
                        D_800F6130[j] = D_800F6130[i];
                        D_800F6130[i] = x;
                        a = &D_800F612C[D_800F6130[i]];
                    }
                }
            }
        }
        if (k == arg0) {
            break;
        }
    }
    return n;
}
