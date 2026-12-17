#include "common.h"

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
} Unk800F8808;

extern u16 *D_800F8808;
extern u8 *D_8010644C;

/* func_800E80E0_ovl1 - name: countInGroups(group, n)
 *
 * Steps through the four entries of group group (bytes of D_8010644C at group * 4), each a count read from resource
 * 0x68 (the u16 at entry * 4 + 4), and returns the place where the running count reaches n, less the entry's
 * number; 0 when it never does.
 *
 * Worth knowing:
 *   - What the groups and counts are is not known.
 */
s32 func_800E80E0_ovl1(s32 arg0, s32 arg1) {
    s32 pad[1];
    s32 n;
    s32 j;
    s32 i;
    s32 cnt;

    n = 0;
    for (j = 0; j < 4; j++) {
#ifdef TARGET_PC
        /* PC: the N64 adds the entry's byte offset to the table's address in an s32; the PC adds it to a byte
         * pointer. */
        u8 *table = (u8 *)D_800F8808;
        Unk800F8808 *entry = (Unk800F8808 *)(table + D_8010644C[arg0 * 4 + j] * 4);
        cnt = entry->unk4;
#else
        cnt = ((Unk800F8808 *)(D_8010644C[arg0 * 4 + j] * 4 + (s32)D_800F8808))->unk4;
#endif
        for (i = 0; i < cnt; i++) {
            if (n >= arg1) {
                return n - j;
            }
            n++;
        }
    }
    return 0;
}
