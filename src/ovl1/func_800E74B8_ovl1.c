#include "common.h"

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
} Unk800F8808;

extern u16 *D_800F8808;
extern u8 *D_8010644C;

/* func_800E74B8_ovl1 - name: findMove(id, move)
 *
 * The position of move among wrestler slot id's moves: his four move groups (D_8010644C[id * 4 + j]) in order, each
 * a run of the move table D_800F8808. Returns 0 when it is not there.
 *
 * Terms:
 *   move table   resource 0x68 (func_800E7238_ovl1), u16 throughout: the number of groups, then for each group where
 *                its moves start and how many there are, then the moves.
 */
#ifdef TARGET_PC
/* PC: the same steps, one to a line. D_800F8808 is a table of u16: its first is the number of groups, then two for
 * each group (where its moves start, how many there are), then the moves. The N64 text reaches group g's entry by
 * adding g * 4 bytes to the table's address in an s32; the PC takes the address of its u16 number g * 2. */
s32 func_800E74B8_ovl1(s32 id, s32 move) {
    s32 n;
    s32 j;
    s32 i;
    s32 group;
    Unk800F8808 *e;
    u16 *p;
    s32 cnt;
    s32 idx;

    n = 0;
    for (j = 0; j < 4; j++) {
        group = D_8010644C[id * 4 + j];
        e = (Unk800F8808 *)&D_800F8808[group * 2];
        idx = e->unk2 + 1;
        cnt = e->unk4;
        p = &D_800F8808[D_800F8808[0] * 2 + idx];
        for (i = 0; i < cnt; i++) {
            if (p[i] == move) {
                return n;
            }
            n++;
        }
    }
    return 0;
}
#else
s32 func_800E74B8_ovl1(s32 arg0, s32 arg1) {
    s32 pad[1];
    s32 n;
    s32 j;
    s32 i;
    Unk800F8808 *e;
    u16 *p;
    s32 cnt;
    s32 idx;

    n = 0;
    for (j = 0; j < 4; j++) {
        e = (Unk800F8808 *)(D_8010644C[arg0 * 4 + j] * 4 + (s32)D_800F8808); idx = e->unk2 + 1; cnt = e->unk4; p = &D_800F8808[D_800F8808[0] * 2 + idx];
        for (i = 0; i < cnt; i++) {
            if (p[i] == arg1) {
                return n;
            }
            n++;
        }
    }
    return 0;
}
#endif
