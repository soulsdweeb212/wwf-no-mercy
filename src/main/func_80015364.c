#include "common.h"

extern u8 D_80076260[];
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80091CC0 */
extern u8 D_80091CC0[][28][0xDC];
#endif
extern u8 D_800A8980[][0x270];
void func_8000E768(void *, s32);
void func_80016464(void *, s16, s16);

void func_80015378(s32 a);
void func_80015364(s32 a) { D_80076260[a] = 1; }
