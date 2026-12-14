#include "common.h"

typedef struct A1 { u8 p0[0xC]; s8 c; u8 p1[5]; s8 d; } A1;
#ifdef TARGET_PC
extern u8 D_8004A040[10], D_8004A04C[10], D_8004A058[0x22];
/* PC: D_8004A045 and D_8004A05A name addresses before a table, which the code reaches with its smallest index there.
 * D_8004A045 lies 7 bytes before D_8004A04C and is read with 7 to 9; D_8004A05A lies 22 bytes before 0x8004A070, which
 * has no name of its own, and is read with 22 to 31. The PC counts from the objects that hold those bytes. */
#define D_8004A045 ((u8 *)((uptr)D_8004A04C - 7))
#define D_8004A05A (D_8004A058 + 2)
#else
extern u8 D_8004A040[], D_8004A045[], D_8004A04C[], D_8004A058[], D_8004A05A[];
#endif
extern u16 ***D_8004A07C[];
#ifndef TARGET_PC /* on PC, D_8004A0A0 is declared below */
extern s32 D_8004A0A0[];
#endif
extern u8 D_8004FD90[];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80018808 */
void func_80018808(void *, void *, s32, u8 *);
#endif

#ifdef TARGET_PC
extern s16 *D_8004A0A0[]; /* PC: the table's entries are addresses, s32 on the N64. */
#endif
void func_800188FC(u8 *arg0, A1 *arg1, s16 arg2, s16 arg3) {
    s8 a, b, c;
    u16 *p;
    a = D_8004A040[arg3];
    if (arg2 < 6) {
        b = D_8004A04C[arg1->c];
        c = D_8004A058[arg1->d];
    } else {
        b = D_8004A045[arg1->c];
        c = D_8004A05A[arg1->d];
    }
    *(u16 *)(arg0 + 0xA8) = D_8004A07C[a][b][c][0];
    *(u16 *)(arg0 + 0x28) = D_8004A07C[a][b][c][1];
    *(u16 *)(arg0 + 0xA0) = D_8004A07C[a][b][c][2];
    func_80018808((arg0[0x254] & 0x40) ? (u8 *)arg1 + 0x36 : (u8 *)arg1 + 9, arg0 + 0x240, D_8004A0A0[arg3], D_8004FD90);
}
