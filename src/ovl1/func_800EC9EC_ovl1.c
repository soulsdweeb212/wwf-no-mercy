#include "common.h"

typedef struct {
    u8 pad0[0x11];
    u8 unk11;
} S80097EC0;

typedef struct {
    u8 unk0;
    u8 pad1[3];
    u16 unk4;
    u16 unk6;
} E800FA720;

void bzero(void *, s32);
void func_800EC6B4_ovl1(void);
extern S80097EC0 D_80097EC0;
#ifdef TARGET_PC
/* PC: D_800F8E94 is +4 of the first of the 0x1C-byte rows (14 u16) at D_800F8E90, the only variable there; the PC
 * reaches the rows from their start. */
extern u16 D_800F8E90[][14];
#else
extern u16 D_800F8E94[][14];
#endif
#ifndef TARGET_PC /* on PC, the file reads D_800F8FAC as the field +8 of the rows of D_800F8FA4 (port_decls.h) */
extern u16 D_800F8FAC[][9];
#endif
extern E800FA720 D_800FA720[];
extern u8 D_80104CF0[];
extern u8 D_80105530;
extern s16 D_801056C8;
extern u8 D_801059F0;
extern s16 D_80105A20;
extern s16 D_80105B58;
extern s16 D_80106144;
extern u8 D_80106160[];
extern u8 D_80106374[];
extern s16 D_80106434;
extern s16 D_801064D8;

/* func_800EC9EC_ovl1 - name: buildRunGrid()
 *
 * Builds the grid of the run's matches for the run kind (run record +0x11). Row i of the grid holds the matches
 * p[i] to p[i + 1] - 1 (p: D_800F8E90's row for the kind, from its +4). For each of the ten rows it stores the cell
 * count in D_80106374 (the largest in D_80105530, the rows that are not empty counted in D_801059F0), and into the
 * list D_80106160 (its start for row i in D_80104CF0[i]) the links from the row's cells to the next row's: for each
 * match, the targets that its list in D_800FA720 names (entries of 8 bytes, +4 the target, 0 and 0xFFFF skipped, the
 * list ending after an entry whose byte 0 is 0), as column << 4 | the target's column in the next row, without
 * repeats; each row ends with 0xFF. Then scrolls to the cursor (scrollGridToCursor, func_800EC6B4_ovl1) and resets
 * the scroll state (D_80105A20, D_801056C8, D_80106434, D_801064D8).
 *
 * Worth knowing:
 *   - D_800F8FAC[j][0] in the C is the field +8 of row j of D_800F8FA4 (the run's matches, 0x12 bytes a row).
 *   - That the links are the paths drawn between matches is inferred.
 */
void func_800EC9EC_ovl1(void) {
    u16 *p;
    E800FA720 *e;
    s32 i;
    s32 j;
    s32 k;
    s32 n;
    s32 x;
    u8 *q;

    D_801059F0 = 0;
    D_80105530 = 0;
#ifdef TARGET_PC
    /* PC: row unk11 of D_800F8E90 from its third u16, as above. */
    p = &D_800F8E90[D_80097EC0.unk11][2];
#else
    p = D_800F8E94[D_80097EC0.unk11];
#endif
    q = D_80106160;
    bzero(q, 0x100);
    n = 0;
    for (i = 0; i < 10; i++) {
        D_80104CF0[i] = n;
        if (p[i] == p[i + 1]) {
            D_80106374[i] = 0;
        } else {
            D_80106374[i] = p[i + 1] - p[i];
            if (D_80105530 < D_80106374[i]) {
                D_80105530 = D_80106374[i];
            }
            for (j = p[i]; j < p[i + 1]; j++) {
#ifdef TARGET_PC
                /* PC: D_800F8FAC[j][0] is the field +8 of row j of D_800F8FA4, the only variable there. */
                e = &D_800FA720[D_800F8FA4[j].unk8];
#else
                e = &D_800FA720[D_800F8FAC[j][0]];
#endif
                do {
                    x = e->unk4;
                    if ((x != 0) & (x != 0xFFFF)) {
                        x = ((j - p[i]) << 4) | (x - p[i + 1]);
                        for (k = D_80104CF0[i]; k < n; k++) {
                            if (q[k] == x) {
                                break;
                            }
                        }
                        if (k == n) {
                            q[n++] = x;
                        }
                    }
                } while ((e++)->unk0 != 0);
            }
            D_801059F0++;
        }
        q[n++] = 0xFF;
    }
    func_800EC6B4_ovl1();
    D_80105A20 = 0;
    D_801056C8 = 0;
    D_80106434 = D_80105B58;
    D_801064D8 = D_80106144;
}
