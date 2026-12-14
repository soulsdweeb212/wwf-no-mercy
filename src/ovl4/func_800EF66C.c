#include "common.h"

typedef struct P { char p0[0x18]; s32 f18; char p1c[0x86]; s16 fA2; char pa4[0x10]; s16 fB4; char pb6[0x38]; u8 fEE; char pef[8]; u8 fF7; } P;
typedef struct A { char p0[0x14]; s32 f14; char p18[0xA]; u16 f22; char p24[8]; SLOT_OF(P) p2C; } A;
extern u8 D_8016B599;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 and func_8012F848 */
int func_800EB6D4(); int func_800EFFB8(); s16 func_8011241C(); int func_8011D05C();
int func_8012F660(); int func_8012F848(); int func_80132C30(); int func_80132E24();
#else
int func_800EFFB8();
s16 func_8011241C();
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8011D05C */
int func_8011D05C();
#endif
int func_8012F660();
int func_80132C30();
int func_80132E24();
#endif

void func_800EF66C(A *a) {
    P *p;
    switch (SLOT_PTR(P, a->p2C)->f18) {
    case 0:
        if (SLOT_PTR(P, a->p2C)->fA2 <= 0) {
            func_80132C30(SLOT_PTR(P, a->p2C), 0, 0);
            SLOT_PTR(P, a->p2C)->fB4 = func_8011241C(SLOT_PTR(P, a->p2C), 0, 10);
            func_8012F848(SLOT_PTR(P, a->p2C), 0x323E, 9);
            SLOT_PTR(P, a->p2C)->f18++;
        }
        break;
    case 1:
        SLOT_PTR(P, a->p2C)->fF7 |= 4;
        if (SLOT_PTR(P, a->p2C)->fA2 == 1) func_8011D05C(SLOT_PTR(P, a->p2C), -2);
        p = SLOT_PTR(P, a->p2C);
        if (p->fEE & 1) {
            func_800EB6D4(p, 0xC7);
        } else {
            if (func_80132E24(SLOT_PTR(P, a->p2C), a->f22)) {
                if (a->f14) {
                    SLOT_PTR(P, a->p2C)->fB4 = 0;
                } else {
                    func_8012F848(SLOT_PTR(P, a->p2C), 0x323F, 14);
                    SLOT_PTR(P, a->p2C)->f18++;
                }
            }
            if (D_8016B599 & 0x40) {
                func_800EB6D4(SLOT_PTR(P, a->p2C), 0xC7);
            } else {
                func_800EFFB8(a, 0);
            }
        }
        break;
    case 2:
        func_8012F660(a, 0);
        break;
    }
}
