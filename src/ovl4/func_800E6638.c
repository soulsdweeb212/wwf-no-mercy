#include "common.h"

typedef struct { u8 p0[0x18]; s32 state; u8 p1[0x78]; u16 f94; u8 p2[0xC]; s16 fA2; u8 p3[0x10]; s16 fB4; u8 p4[0x2E]; u8 fE4; u8 p5[7]; u8 fEC; } P;
typedef struct { u8 p0[0x14]; s32 f14; u8 p1[0xA]; u16 f22; u8 p2[8]; SLOT_OF(P) p; SLOT_OF(void) q; } O;
extern u8 D_8016B599;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 and func_80134420 */
extern void func_80134420(P *, s32, s32);
extern void func_8012F848(P *, s32, s32);
#endif
extern void func_801356A4(P *, s32);
extern void func_800EB948(P *, s32);
extern s16 func_8011241C(P *, s32, s32);
extern void func_80132C30(P *, s32, s32);
extern s32 func_80132E24(P *, u16);
extern void func_8012F660(O *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80112074 */
extern void func_80112074(void *, P *);
#endif

void func_800E6638(O *o) {
    P *p = SLOT_PTR(P, o->p);
    switch (p->state) {
    case 0:
        func_80134420(p, 0, 0);
        func_8012F848(p, 0x2F73, 2);
        p->state++;
    case 1:
        func_801356A4(SLOT_PTR(P, o->p), 0);
        if (p->fA2 <= 0) func_800EB948(p, 2);
        break;
    case 2:
        p->fB4 = func_8011241C(p, 0, 9);
        p->fE4 = 0;
        func_80132C30(p, 0, 0);
        p->state++;
    case 3:
        func_8012F848(p, 0x2F74, 3);
        p->fE4++;
        p->state++;
    case 4:
        p->fEC |= 0x10;
        if ((D_8016B599 & 0x40) && (p->f94 & 4)) {
            p->state++;
            break;
        }
        if (!func_80132E24(p, o->f22)) break;
        if (o->f14 == 0) {
            p->state++;
            break;
        }
        p->fB4 = 0;
        break;
    case 5:
        func_8012F848(p, 0x2F75, 3);
        func_8012F660(o, 0);
        break;
    case 6:
        func_80112074(SLOT_PTR(void, o->q), p);
        func_8012F848(p, 0x2F76, 2);
        p->state++;
        break;
    case 7:
        if (p->fA2 <= 0) func_800EB948(p, 3);
        break;
    }
}
