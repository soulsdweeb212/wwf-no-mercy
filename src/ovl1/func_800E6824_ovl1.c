#include "common.h"

typedef struct {
    u8 pad0[0x264];
    s16 unk264;
    s16 unk266;
    u16 unk268;
    u16 unk26A;
    s16 unk26C;
    u8 pad26E[0xAA];
} Ent;

typedef struct {
    u16 unk0;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u8 pad6[0x2E];
} Src;

typedef struct {
    u8 pad0[0x68];
    Src unk68[7];
} S800A3E48;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000AD94 and func_8000AE38 */
s32 func_8000AD94(s16, s32);
s32 func_8000AE38(s32);
#endif
void func_80025C98(s16, s16, s16);
extern s8 D_80091CB5[];
extern u8 D_80097EB8[];
extern u8 D_80097FD8;
extern S800A3E48 D_800A3E48;
extern u16 D_800A9984[];
#ifdef TARGET_PC
/* PC: D_800AA084 is the s32 at +0x34 of overlay 4's D_800AA050, the only variable there (docs/port.md, "Names inside
 * other objects"). */
extern s32 D_800AA050[];
#define D_800AA084 D_800AA050[0x34 / 4]
#else
extern s32 D_800AA084;
#endif
extern Ent *D_80106128;
#ifdef TARGET_PC
/* PC: row D_800AA084 of D_800A3E48's table at +0x68. D_800AA084 can be -1 (seen in soak runs): the N64 computes
 * +0x68 + D_800AA084 * 0x34 and then reads the 0x34 bytes before the table, +0x34 of D_800A3E48, still inside the
 * variable. The view's array type has no row -1, so that row is reached through a byte address in the variable. */
#define ROW_BEFORE_TABLE 0x34 /* offsetof(S800A3E48, unk68) - sizeof(Src): row -1 */

static Src *titleRow(void) {
    u8 *object = (u8 *)&D_800A3E48;

    if (D_800AA084 >= 0) {
        return &D_800A3E48.unk68[D_800AA084];
    }
    if (D_800AA084 == -1) {
        return (Src *)(object + ROW_BEFORE_TABLE);
    }
    port_fatal("func_800E6824_ovl1: row %d of D_800A3E48 lies outside the variable", D_800AA084);
}
#endif

/* func_800E6824_ovl1 - name: chooseWrestlerVariant(index)
 *
 * Only when D_80097FD8 is 3: works out a number k for menu wrestler index from the four entries of D_80091CB5,
 * D_800A9984 and D_80097EB8 (his id +0x264 and costume +0x26C) and the pair row D_800AA084 of D_800A3E48, and calls
 * func_80025C98(index, index, k), with -1 when nothing matches; k becomes 7 for id 2 and 8 when func_8000AD94(id,
 * 0x29) is not 0.
 *
 * Worth knowing:
 *   - What k selects is not known; "variant" is inferred.
 *   - func_8000AD94 is defined void on the N64; the value read is what its own call left in v0.
 */
void func_800E6824_ovl1(s32 arg0) {
    Ent *p = &D_80106128[arg0];
    s32 found;
    s32 k;
    s32 i;

    if (D_80097FD8 == 3) {
        found = 0;
        k = D_800AA084;
        for (i = 0; i < 4; i++) {
            if (D_80091CB5[i] != -1) {
                k = -1;
                if (D_800A9984[i] == p->unk264 && D_80097EB8[i] == p->unk26C) {
                    k = D_80091CB5[i];
                    found = 1;
                    break;
                }
            }
        }
        if (k == -1) {
            func_80025C98(arg0, arg0, -1);
            return;
        }
#ifdef TARGET_PC
        /* PC: the row that D_800AA084 picks comes from titleRow(), as the N64 computes it (+0x68 + D_800AA084 * 0x34),
         * also for D_800AA084 -1; then the same tests. */
        Src *row = titleRow();

        if (k == 1) {
            if (func_8000AE38(row->unk2) == p->unk264 && row->unk4 == p->unk26C) {
                found = 1;
            } else if (func_8000AE38(row->unk3) == p->unk264 && row->unk5 == p->unk26C) {
                found = 1;
            }
        } else {
            if (func_8000AE38(row->unk2) == p->unk264 && row->unk4 == p->unk26C) {
                found = 1;
            }
        }
#else
        if (k == 1) {
            if (func_8000AE38(D_800A3E48.unk68[D_800AA084].unk2) == p->unk264 && D_800A3E48.unk68[D_800AA084].unk4 == p->unk26C) {
                found = 1;
            } else if (func_8000AE38(D_800A3E48.unk68[D_800AA084].unk3) == p->unk264 && D_800A3E48.unk68[D_800AA084].unk5 == p->unk26C) {
                found = 1;
            }
        } else {
            if (func_8000AE38(D_800A3E48.unk68[D_800AA084].unk2) == p->unk264 && D_800A3E48.unk68[D_800AA084].unk4 == p->unk26C) {
                found = 1;
            }
        }
#endif
        if (found != 0) {
            if (k == 0) {
                if (p->unk264 == 2) {
                    k = 7;
                } else if (func_8000AD94(p->unk264, 0x29) != 0) {
                    k = 8;
                }
            }
            func_80025C98(arg0, arg0, k);
        } else {
            func_80025C98(arg0, arg0, -1);
        }
    }
}
