#include "common.h"

typedef struct W {
    char pad0[0x14];
    s32 unk14;
    s32 unk18;
    char pad1C[0x20];
    s32 unk3C;
    char pad40[8];
    s32 unk48;
    char pad4C[0x3E];
    u16 unk8A;
    char pad8C[0x44];
    s16 unkD0;
} W;
typedef struct A {
    char pad0[0x20];
    u16 unk20;
    u16 unk22;
    char pad24[8];
    SLOT_OF(W) unk2C;
} A;
typedef struct T {
    u16 unk0;
    char pad2[0xB2];
} T;
#ifdef TARGET_PC
/* PC: D_8016AE30 is inside the records at D_8016AE10. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through the records. */
extern u8 D_8016AE10[];
#define D_8016AE30 ((T *)(D_8016AE10 + 0x20))
#else
extern T D_8016AE30[];
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 */
void func_800EB6D4(W *, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EC484 */
s32 func_800EC484(W *, u16);
#endif
s32 func_8012A400(W *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(W *, s32, s32);
#endif

void func_8012A648(A *arg0) {
    W *w = SLOT_PTR(W, arg0->unk2C);
    u16 btn;

    w->unk8A |= 0x100;
    func_8012F848(w, (w->unk48 == 5) ? 0x32BD : 0x32AB, 0);
    if (func_8012A400(w) != 0) {
        return;
    }
    switch (w->unk18) {
        case 0:
            w->unkD0 = 0;
            w->unk18++;
            break;
        case 1:
            if (D_8016AE30[w->unk3C].unk0 & 0x4000) {
                break;
            }
            if (func_800EC484(w, arg0->unk22) != 0) {
                break;
            }
            if ((arg0->unk20 & 0x400) && (arg0->unk20 & 0xC)) {
                func_800EB6D4(w, 0xB6);
                break;
            }
            if (arg0->unk20 & 0xC00) {
                w->unkD0++;
            } else {
                w->unkD0 = 0;
            }
            if (w->unk14 == 0xB1) {
                if ((arg0->unk20 & 0x800) && w->unkD0 >= 0x10) {
                    func_800EB6D4(w, 0xBD);
                    break;
                }
                if ((arg0->unk20 & 0x400) && w->unkD0 >= 0x10) {
                    func_800EB6D4(w, 0xB0);
                    break;
                }
                btn = arg0->unk20;
                if (btn & 0x8000) {
                    func_800EB6D4(w, 0xB8);
                } else if (btn & 0x4000) {
                    func_800EB6D4(w, 0xB7);
                } else if (btn & 0x10) {
                    func_800EB6D4(w, 0x4C);
                    w->unk18 = 5;
                }
            } else {
                btn = arg0->unk20;
                if (btn & 0x4000) {
                    func_800EB6D4(w, 0xB9);
                } else if (btn & 0x800) {
                    func_800EB6D4(w, (w->unk48 >= 4) ? 0xAF : 0xAC);
                } else if ((btn & 0x400) && w->unkD0 >= 0x10) {
                    func_800EB6D4(w, (w->unk48 >= 2) ? 0xAD : 0xAB);
                }
            }
            break;
    }
}
