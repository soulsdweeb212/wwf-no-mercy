#include "common.h"

typedef struct P { char p0[0x48]; int st; char pa[4]; short s50; char p1[0x30]; unsigned short f82; } P;
#ifdef TARGET_PC /* on PC, the field holds a 4-byte handle, and the type it stands for needs a name */
typedef struct { char p0[0x38]; int flags; } Q2E4;
typedef struct Q { char p0[0x2E4]; u32 q; } Q;
#else
typedef struct Q { char p0[0x2E4]; struct { char p0[0x38]; int flags; } *q; } Q;
#endif
extern P *D_8015A6F0;
extern Q *D_8016B8E8;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800FCEB4 */
extern void func_800FCEB4(int, P *, int, int);
#endif

int func_800F9D70(int arg0) {
    int a0, a2, a3;
    switch (arg0) {
    case 0: a2 = 0x3C; a3 = 0x4000; a0 = 0x5C; break;
    case 1: a2 = 0x2D; a3 = 0x2000; a0 = 0x5B; break;
    case 2: a2 = 0x1E; a3 = 0x40000; a0 = 0x43; break;
    default: return 0;
    }
    if (D_8015A6F0->f82 & 1) {
        if (D_8015A6F0->st == 0xF && a2 < D_8015A6F0->s50 && (SLOT_PTR(Q2E4, D_8016B8E8->q)->flags & a3)) {
#ifdef TARGET_PC /* on PC, only the argument that func_800FCEB4 reads: it writes a1 before it reads it, and no a2, a3 */
            func_800FCEB4(a0);
#else
            func_800FCEB4(a0, D_8015A6F0, a2, a3);
#endif
            return 1;
        }
        return 0;
    }
    return 0;
}
