#include "common.h"

#ifdef TARGET_PC /* on PC, pointers: func_8013092C and func_8013140C reach their records through them */
extern void *D_801593E8;
extern void *D_801593EC;
#else
extern s32 D_801593E8;
extern s32 D_801593EC;
#endif
#ifdef TARGET_PC
/* PC: D_801593F8 is inside the object at D_801593F0. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through that object. */
extern s32 D_801593F0[11];
#define D_801593F8 D_801593F0[2]
#else
extern s32 D_801593F8;
#endif
extern s32 D_80162A7C;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_8016B57C */
extern s32 D_8016B57C;
#endif

void func_801308FC(void) {
    D_80162A7C = 0;
    D_801593F8 = 0;
    D_801593E8 = D_8016B57C;
#ifdef TARGET_PC /* on PC, the sum is an address */
    D_801593EC = (u8 *)D_8016B57C + 0x7080;
#else
    D_801593EC = D_8016B57C + 0x7080;
#endif
}
