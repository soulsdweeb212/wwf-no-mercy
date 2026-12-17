#include "common.h"

extern u8 D_80076260[];
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80091CC0 */
extern u8 D_80091CC0[][28][0xDC];
#endif
extern u8 D_800A8980[][0x270];
void func_8000E768(void *, s32);
void func_80016464(void *, s16, s16);

void func_80015378(s32 a);
/* func_80015364 - name: wrestlerJointFlagOn(slot)
 *
 * Sets D_80076260[slot] to 1: a byte per wrestler slot that func_80015540 tests before it moves some of his joints
 * (those D_8004804C marks). func_80015378 clears it.
 */
void func_80015364(s32 a) { D_80076260[a] = 1; }
