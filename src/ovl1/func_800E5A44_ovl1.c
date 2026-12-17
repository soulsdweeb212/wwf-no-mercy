#include "common.h"

void bcopy(void *, void *, s32);
void bzero(void *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000AE78 */
s32 func_8000AE78(void);
#endif
void func_800E31C4_ovl1(s32);
void func_800E347C_ovl1(void);
extern u8 *D_800F6134;

/* func_800E5A44_ovl1 - name: storeEditedWrestler(id)
 *
 * Copies the edited wrestler, kept at D_800F6134 + 0x5868 (0x114 bytes) and + 0x6A68 (0xDC bytes), into the save
 * block's row for wrestler id (row = func_8000AE78(id)), clears the first 0x12 bytes of the edit, and calls
 * func_800E347C_ovl1 and func_800E31C4_ovl1(id).
 *
 * Terms:
 *   row   func_8000AE78's number for a wrestler id: 0 to 0x53 from its table, 0 also when the id is not found, or
 *         id - 0xAAD for ids 0xBnn (inferred: the rows in use start at 1).
 *
 * Worth knowing:
 *   - The N64 C calls func_8000AE78 with no argument: it gets id, still in a0.
 *   - The rows are 0x114 bytes from D_800F6134 and 0xDC bytes from D_800F6134 + 0x2314, row 1 first.
 *   - That D_800F6134 is the save block and the copy an edited (created) wrestler is inferred.
 */
void func_800E5A44_ovl1(s32 arg0) {
#ifdef TARGET_PC
    /* PC: the N64 calls func_8000AE78 with no argument, and it gets arg0, which is still in a0 (no instruction before
     * the jal writes a0). The PC passes it. */
    s32 n = func_8000AE78(arg0);
#else
    s32 n = func_8000AE78();
#endif

    bcopy(D_800F6134 + 0x5868, D_800F6134 + (n * 0x114 - 0x114), 0x114);
    bcopy(D_800F6134 + 0x6A68, D_800F6134 + (n * 0xDC + 0x2314), 0xDC);
    bzero(D_800F6134 + 0x5868, 0x12);
    func_800E347C_ovl1();
    func_800E31C4_ovl1(arg0);
}
