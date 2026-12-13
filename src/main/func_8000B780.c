#include "common.h"

#ifndef TARGET_PC /* on PC, bzero is declared below, with the types of its definition */
s32 bzero();
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80007F94 and D_80047EA4 */
s32 func_80007F94();
extern u16 *D_80047EA4;
#endif

#ifdef TARGET_PC
/* PC: the same calls with the record and the strings as pointers, which the N64 code keeps in s32 variables. */
void bzero(void *, s32);

void func_8000B780(void *record, s32 a1) {
    u8 *a0 = record;
    u16 *e = (u16 *)D_80047EA4 + a1;

    bzero(a0, 0x15);
    func_80007F94(a0, D_80047EA4 + e[0]);
    bzero(a0 + 0x15, 0xB);
    func_80007F94(a0 + 0x15, D_80047EA4 + e[1]);
    bzero(a0 + 0x20, 0x11);
    func_80007F94(a0 + 0x20, D_80047EA4 + e[2]);
}
#else
void func_8000B780(s32 a0, s32 a1) {
    u16 *tbl = D_80047EA4;
    u16 *e;
    s32 p;
    bzero(a0, 0x15);
    a1 <<= 1;
    a1 += (s32)tbl;
    e = (u16 *)a1;
    func_80007F94(a0, (s32)D_80047EA4 + e[0]);
    p = a0 + 0x15;
    bzero(p, 0xB);
    func_80007F94(p, (s32)D_80047EA4 + e[1]);
    bzero(a0 + 0x20, 0x11);
    func_80007F94(a0 + 0x20, (s32)D_80047EA4 + e[2]);
}
#endif
