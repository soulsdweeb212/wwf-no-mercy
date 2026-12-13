#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares D_80158E90 */
extern s32 D_80158E90;
#endif
extern s16 D_80158E94;

#ifdef TARGET_PC /* on PC, arg0 is the address that D_80158E90 keeps */
void func_800DCC74(void *arg0) {
#else
void func_800DCC74(s32 arg0) {
#endif
    if (D_80158E90 == 0) {
        D_80158E90 = arg0;
        D_80158E94 = 0;
    }
}
