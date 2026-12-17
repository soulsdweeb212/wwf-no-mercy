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

/* Only calls func_80108970_ovl2. */
void func_80108E0C_ovl2(void) {
    func_80108970_ovl2();
}
#endif
