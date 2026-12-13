#include "common.h"

extern s32 D_80159218[];
extern s32 D_80159200;
extern s32 D_80159204;
extern s32 D_8015920C;
extern u8 D_8016B8F0[];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8011D100 */
s32 func_8011D100(s32, s32);
#endif
void func_80138E80(void *, s32, s32);
void func_80118A20(void *, void *, s32, s32);

s32 func_80117F14(s32 i) {
    return D_80159218[i];
}



