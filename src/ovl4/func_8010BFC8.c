#include "common.h"

typedef struct {
    int id; int state; char p8[4]; u16 c; char pe[2]; u16 h10; char p12[6]; int f18; char p1c[0x48]; int f64;
} S;
typedef struct { char p0[0x26]; u16 h26; u16 h28; } Q;
typedef struct { char p0[0x14]; int f14; char p18[0x4C]; int f64; char p68[0x2E0]; SLOT_OF(Q) q; } X;
extern S *D_8015A6F0;
extern X *D_8016B8E8;
extern int func_8012DFF4();
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800FCEB4 */
extern void func_800FCEB4();
#endif

void func_8010BFC8(void) {
    Q *q;
    switch (D_8015A6F0->state) {
    case 0:
        if (D_8016B8E8->f64 == 2) {
            if (D_8015A6F0->f64 > 0) D_8015A6F0->h10 = 0x200;
            else D_8015A6F0->h10 = 0x100;
        } else {
            if (D_8015A6F0->f64 > 0) D_8015A6F0->h10 = 0x100;
            else D_8015A6F0->h10 = 0x200;
        }
        D_8015A6F0->f18 = func_8012DFF4() & 0xC;
        D_8015A6F0->state++;
        break;
    case 1:
        if (--D_8015A6F0->f18 <= 0 || D_8016B8E8->f14 != 1) {
            func_800FCEB4(0);
            break;
        }
        switch (D_8015A6F0->id) {
        case 0x7C:
            q = SLOT_PTR(Q, D_8016B8E8->q);
            if (q && (q->h26 & 0x800) && (q->h28 & 8)) func_800FCEB4(0);
            else D_8015A6F0->c = 0x800;
            break;
        case 0x7D:
            q = SLOT_PTR(Q, D_8016B8E8->q);
            if (q && (q->h26 & 0x400) && (q->h28 & 4)) func_800FCEB4(0);
            else D_8015A6F0->c = 0x400;
            break;
        case 0x7E:
            func_800FCEB4(0);
            break;
        }
        break;
    case 2:
        func_800FCEB4(0);
        break;
    case 3:
        switch (D_8016B8E8->f14) {
        case 2:
        case 0x30:
            break;
        default:
            func_800FCEB4(0);
            break;
        }
        break;
    }
}
