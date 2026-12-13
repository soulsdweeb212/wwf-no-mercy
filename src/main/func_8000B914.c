#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800015B4 */
s32 func_800015B4(s32, s32, s32, s32, f32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800007D4, func_80003C94, func_8000AE78 and func_8000C4FC */
s32 func_8000C4FC();
s32 func_800007D4();
s32 func_80003C94();
s32 func_8000AE78();
#endif
#ifndef TARGET_PC /* on PC, bzero is declared below, with the types of its definition */
s32 bzero();
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80007F94 and D_80047EA4 */
s32 func_80007F94();
extern u16 *D_80047EA4;
#endif
extern u8 *D_80047124[];

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000C548 */
void func_8000C548(s32 a0, s32 a1, s8 a2, s32 a3, s32 a4, f32 a5);
#endif

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000C314 */
void func_8000C314(s32 *p, s16 a1, s16 a2, s16 a3);
#endif

#ifdef TARGET_PC
/* PC: the same calls with the record as a pointer, an s32 on the N64. func_80003C94 returns its descriptor, which the
 * N64 callers give a buffer for in a0. */
void bzero(void *, s32);

void func_8000B914(s32 a0, void *record) {
    u8 *a1 = record;
    u8 *s0;

    bzero(a1, 0xD8);
    bzero(a1, 0xB8);
    bzero(a1 + 0xB8, 0x20);
    if (a0 != 0) {
        s0 = D_80047124[func_8000AE78(a0) * 4];
        func_80003C94(*(u16 *)(s0 + 0xA), a1);
        func_80003C94(*(u16 *)(s0 + 0xC), a1 + 0xB8);
    }
}
#else
void func_8000B914(s32 a0, s32 a1) {
    u8 sp10[16];
    u8 sp20[16];
    s32 s2;
    u8 *s0;
    bzero(a1, 0xD8);
    bzero(a1, 0xB8);
    s2 = a1 + 0xB8;
    bzero(s2, 0x20);
    if (a0 != 0) {
        s0 = D_80047124[func_8000AE78(a0) * 4];
        func_80003C94(sp10, *(u16 *)(s0 + 0xA), a1);
        func_80003C94(sp20, *(u16 *)(s0 + 0xC), s2);
    }
}

#endif
