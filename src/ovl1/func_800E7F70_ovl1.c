#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares D_800F6600 (WrestlerGroup, the same fields) */
typedef struct {
    u16 unk0;
    u16 unk2;
    u8 *unk4;
} Unk800F6600;

extern Unk800F6600 D_800F6600[];
#endif
extern u8 *D_80105B64;
extern s32 D_80106430;
extern u8 *D_8010644C;

/* func_800E7F70_ovl1 - name: collectGroup(group)
 *
 * Copies into D_80105B64 the indexes of menu group `group` (D_800F6600) whose byte at D_8010644C + index * 4 is not
 * 0, counts them in D_80106430 and returns the count.
 *
 * Terms:
 *   group   a row of D_800F6600 (33 rows of a text id, a count and the address of that many one-byte indexes; the
 *           last row lists every index).
 *
 * Worth knowing:
 *   - D_80105B64 and D_8010644C hold addresses: the list is written and the bytes read where they point.
 *   - That the indexes are wrestlers and a 0 in D_8010644C means one who is not available is inferred.
 */
s32 func_800E7F70_ovl1(s32 arg0) {
    s32 pad[1];
    s32 i;
    u8 *p;
    u8 *q;
    u8 c;

    D_80106430 = 0;
    q = D_800F6600[arg0].unk4;
    for (i = 0; i < D_800F6600[arg0].unk2; i++) {
        c = q[i];
        if (D_8010644C[c * 4] != 0) {
            D_80105B64[D_80106430] = c;
            D_80106430++;
        }
    }
    return D_80106430;
}
