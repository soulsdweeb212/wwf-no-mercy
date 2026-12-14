#include "common.h"

typedef struct T { u16 f0; u16 pad; u16 f4; char p6[0x2E]; u16 f34; char p36[0x322]; } T;
typedef struct P { char p0[0x10]; s32 f10; s32 f14; s32 f18; char p1c[0x88]; s16 fA4; char pa6[0x66]; s32 f10C; char p110[0x188]; s32 f298; char p29c[0x50]; u8 f2EC; } P;
typedef struct A { char p0[0x2C]; SLOT_OF(P) p2C; } A;
#ifdef TARGET_PC
/* PC: D_80159A10 is inside the records at D_80159990. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through the records. */
extern u8 D_80159990[];
#define D_80159A10 ((T *)(D_80159990 + 0x80))
#else
extern T D_80159A10[];
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C00C, func_8012C928 and func_8012F848 */
int func_8012BF50(); int func_8012C00C(P *, float); int func_8012C928(P *, float, int, int);
int func_8012F660(); int func_8012F848();
#else
int func_8012BF50();
int func_8012F660();
#endif

void func_800EAD70(A *a) {
    int r;
    switch (SLOT_PTR(P, a->p2C)->f18) {
    case 0:
        func_8012F848(SLOT_PTR(P, a->p2C), 0x2ECB, 3);
        if (!(D_80159A10[SLOT_PTR(P, a->p2C)->f10].f4 & 2)) {
            D_80159A10[SLOT_PTR(P, a->p2C)->f10].f34 += SLOT_PTR(P, a->p2C)->f2EC;
        }
        SLOT_PTR(P, a->p2C)->f10C = SLOT_PTR(P, a->p2C)->f298;
        SLOT_PTR(P, a->p2C)->f18++;
    case 1:
        r = func_8012BF50(SLOT_PTR(P, a->p2C), 0, -1);
        if (r != -1) {
            if (r < 4) {
                if (D_80159A10[r].f0 & 8) {
                    if (SLOT_PTR(P, a->p2C)->fA4 >= 14) {
                        func_8012C00C(SLOT_PTR(P, a->p2C), 8.0f);
                    }
                } else {
                    func_8012C00C(SLOT_PTR(P, a->p2C), 4.0f);
                }
            }
        }
        func_8012F660(a, 0);
        break;
    }
    func_8012C928(SLOT_PTR(P, a->p2C), 1.0f, 0, 2);
}
