#include "common.h"

#ifdef TARGET_PC
/* PC: the N64 function takes no parameters, but nothing in it writes a0, a1 or a2, so its caller's three arguments
 * (func_80108E28_ovl2 passes three) reach func_80108970_ovl2 unchanged. The PC takes them and passes them on. */
void func_80108970_ovl2(s32 to, s32 from, s32 flags);

void func_80108E0C_ovl2(s32 to, s32 from, s32 flags) {
    func_80108970_ovl2(to, from, flags);
}
#else
void func_80108970_ovl2(void);

/* func_80108E0C_ovl2 - name: copyWrestlerToSlot(to, from, flags)
 *
 * Copies slot from's wrestler and costume into slot to of D_801064B0 and D_80106660, with flags (func_80108970_ovl2).
 *
 * Worth knowing:
 *   - Declared without parameters: its three arguments reach func_80108970_ovl2 in a0 to a2 unchanged.
 */
void func_80108E0C_ovl2(void) {
    func_80108970_ovl2();
}
#endif
