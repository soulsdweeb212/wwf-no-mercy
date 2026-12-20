#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800E9EBC_ovl1 */
void func_800E9EBC_ovl1(s32, s32, u16);
#endif
#ifdef TARGET_PC
/* PC: the N64 C reaches three variables from the variable before each (D_8009ED0C[3] is D_8009ED18, D_800A9358[0x1B]
 * D_800A93C4, D_800A93C8[0x14] D_800A9418), which on the PC are other variables; the PC names them. */
extern s32 D_8009ED18;
extern s32 D_800A93C4;
extern s32 D_800A9418;
#else
extern s32 D_8009ED0C[];
extern s32 D_800A9358[];
extern s32 D_800A93C8[];
#endif
extern u16 D_800F8B90[];

/* func_800EA1F4_ovl1 - name: drawChosenListScreen()
 *
 * drawChosenList(D_8009ED0C[3] + 0x80, 0xF65F or 0xF65E (by D_800A9358[0x1B] != -1), D_800F8B90[(D_800A93C8[0x14]
 * >> 1) & 3]).
 */
#ifdef TARGET_PC
/* PC: the three variables by their names, as above. */
void func_800EA1F4_ovl1(void) {
    s32 n = D_800A9418 >> 1;

    func_800E9EBC_ovl1(D_8009ED18 + 0x80, (D_800A93C4 != -1) ? 0xF65F : 0xF65E, D_800F8B90[n & 3]);
}
#else
void func_800EA1F4_ovl1(void) {
    s32 n = D_800A93C8[0x14] >> 1;

    func_800E9EBC_ovl1(D_8009ED0C[3] + 0x80, (D_800A9358[0x1B] != -1) ? 0xF65F : 0xF65E, D_800F8B90[n & 3]);
}
#endif
