#include "common.h"

extern u8 D_800F65A8[];
#ifdef TARGET_PC
/* PC: D_800F6702 is the count of the last row of D_800F6600 (port_decls.h, WrestlerGroup), the only variable there. */
#define D_800F6702 D_800F6600[32].unk2
#else
extern u16 D_800F6702;
#endif
extern u16 D_800F6850[];

/* func_800E867C_ovl1 - name: findInFullGroup(id)
 *
 * Walks the indexes of the last menu group (D_800F65A8, D_800F6702 of them; the C names that row's list and count on
 * their own) and, when it finds the wrestler id (D_800F6850[index] == id), returns 1 if index 0x72 came before it or
 * is its own index, else 0; -1 when id is not in the list.
 *
 * Worth knowing:
 *   - What index 0x72 marks is not known.
 */
s32 func_800E867C_ovl1(s32 arg0) {
    s32 found = 0;
    s32 i;
    s32 pad[1];

    for (i = 0; i < D_800F6702; i++) {
        u8 c = D_800F65A8[i];

        if (c == 0x72) {
            found = 1;
        }
        if (arg0 == D_800F6850[c]) {
            return found;
        }
    }
    return -1;
}
