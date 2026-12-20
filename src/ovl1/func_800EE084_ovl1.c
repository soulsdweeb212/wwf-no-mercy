#include "common.h"

typedef struct {
    s32 v[4];
} Order;

typedef struct {
    u8 pad0[0x6C];
    u32 unk6C[4];
} S8009FDEC;

typedef struct {
    s32 unk0;
    u8 pad4[0x18];
} E800A3DD8;

extern s32 D_800457AC;
extern S8009FDEC D_8009FDEC;
#ifdef TARGET_PC
/* PC: D_800A3DD8 is +0x18 of the first of the four rows at D_800A3DC0 (port_decls.h, EntrantRow), the only variable
 * there; the PC reaches the rows from their start. */
extern EntrantRow D_800A3DC0[4];
#else
extern E800A3DD8 D_800A3DD8[];
#endif
extern s32 D_800A4038[];
extern s32 D_800A8958[];
extern u8 D_800A9358[];
extern u16 D_800BD4D0[];
extern Order D_801036C0;

/* func_800EE084_ovl1 - name: orderResults(out)
 *
 * Sorts the four places of D_801036C0 by the numbers at D_8009FDEC + 0x6C (largest first) and writes each place's
 * wrestler code (id | costume << 12) into out: for five or more entrants (D_800457AC) from D_800BD4D0 and D_800A9358
 * at the index that row place of D_800A3DC0 holds at +0x18 (low 3 bits), else from D_800A4038 and D_800A8958 at the
 * place's low 2 bits. Sets out's byte 9 to 1.
 *
 * Worth knowing:
 *   - The C names +0x18 of the rows D_800A3DD8.
 *   - Overlay 4's recordDecision (func_80118A20) writes a loser's match time (D_8016B930[0] * 60 + D_8016B930[1])
 *     at D_8009FDEC + 0x6C, so the order is who lasted longest (inferred: minutes and seconds).
 */
void func_800EE084_ovl1(s16 *arg0) {
    Order t = D_801036C0;
    s32 i;
    s32 j;
    s32 k;
    s32 tmp;
    s32 x;
    s32 y;

    for (i = 0; i < 3; i++) {
        for (j = i; j < 4; j++) {
            if (D_8009FDEC.unk6C[t.v[i]] < D_8009FDEC.unk6C[t.v[j]]) {
                tmp = t.v[i];
                t.v[i] = t.v[j];
                t.v[j] = tmp;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (D_800457AC >= 5) {
#ifdef TARGET_PC
            /* PC: row t.v[i] of D_800A3DC0; its +0x18 is the N64's D_800A3DD8[t.v[i]]. */
            s32 k = D_800A3DC0[t.v[i]].unk18 & 7;
#else
            s32 k = D_800A3DD8[t.v[i]].unk0 & 7;
#endif

            arg0[i] = (D_800BD4D0[k] & 0xFFF) | (D_800A9358[k] << 12);
        } else {
            s32 k = t.v[i] & 3;

            arg0[i] = (D_800A4038[k] & 0xFFF) | (D_800A8958[k] << 12);
        }
    }
    ((u8 *)arg0)[9] = 1;
}
