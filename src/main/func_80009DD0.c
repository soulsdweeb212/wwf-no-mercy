#include "common.h"

void func_80009958(s32, s32, s32 *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80009C94 */
void func_80009C94(s32, s32, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80003C94 */
void func_80003C94(s32 *, s32, void *, s32);
#endif
extern u8 D_80069662;
extern u16 D_80045980[];
extern u8 D_80065E60[];

void func_80009934(s32 a0, u16 a1, s32 a2);

s32 func_80009654(s32 a0, s32 a1);

#ifdef TARGET_PC
/* PC: a0 and a1 are addresses (the text table's entry and a buffer), s32 on the N64. */
void func_80009DD0(void *a0, void *a1, s32 a2) {
#else
void func_80009DD0(s32 a0, s32 a1, s32 a2) {
#endif
    s32 i;
    switch (a2) {
    case 0x20:
        func_80009C94(a0, a1, D_80069662);
    case 0x30:
        func_80009C94(a0, a1, D_80069662);
        break;
    case 0x10:
        for (i = 6; i > 0; i--) {
            func_80009C94(a0, a1, i & 0xFF);
        }
        break;
    }
}

