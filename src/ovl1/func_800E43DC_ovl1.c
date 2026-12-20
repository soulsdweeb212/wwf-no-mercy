#include "common.h"

void bcopy(void *, void *, s32);
void func_80004EE8(void);
extern u8 *D_800F6134;
#ifdef TARGET_PC
/* PC: overlay 2 uses 0x801582C8 for memory of its own (inside D_80152750); this file means overlay 3's variable (only
 * overlay 3's func_80132628_ovl3 calls it; pc_rules 3.9; port_decls.h declares it). */
#define D_801582C8 D_801582C8_ovl3
#else
extern s32 D_801582C8[];
#endif

/* func_800E43DC_ovl1 - name: saveBlock6BD0Word(index)
 *
 * Copies word index of D_801582C8 to +0x6BD0 + index * 4 of the save image (D_800F6134) and saves it
 * (func_80004EE8). loadBlock6BD0 (func_800E4420_ovl1) reads all 24 words back.
 *
 * Worth knowing:
 *   - D_801582C8 lies in overlay 3's memory, and only overlay 3's func_80132628_ovl3 calls this function.
 */
void func_800E43DC_ovl1(s32 arg0) {
    bcopy(&D_801582C8[arg0], D_800F6134 + (arg0 * 4 + 0x6BD0), 4);
    func_80004EE8();
}
