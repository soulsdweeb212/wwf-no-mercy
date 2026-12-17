#include "common.h"

#ifdef TARGET_PC
/* PC: port_decls.h declares func_80005BE4. D_800F6138 keeps the address of the controllers' message queue that it
 * returns, an s32 on the N64. */
extern s32 *D_800F6138;
#else
s32 func_80005BE4();
extern s32 D_800F6138;
#endif

/* func_800E4BA4_ovl1 - name: pakTakeBus()
 *
 * Takes the controllers' bus (func_80005BE4) and keeps the address of its message queue in D_800F6138, which the
 * Controller Pak's libultra functions take.
 */
void func_800E4BA4_ovl1(void) {
    D_800F6138 = func_80005BE4();
}
