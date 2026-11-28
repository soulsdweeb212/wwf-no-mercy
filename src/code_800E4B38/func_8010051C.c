#include "common.h"

typedef struct {
    char p0[4];
    s32 state;
    char p8[4];
    s16 c;
    char pe[0x12];
    s32 u20;
    s32 u24;
    char p28[0x20];
    s32 u48;
    char p4c[0x14];
    f32 u60;
    char p64[0x1E];
    u16 u82;
} S;
extern S *D_8015A6F0;
extern f64 D_8014FD88;
void func_800FCEB4(s32);
s32 func_8012E040(s32);

void func_8010051C(void) {
    s32 s0;
    S *p = D_8015A6F0;
    switch (p->state) {
    case 0:
        p->c = 0x20;
        p->state = p->state + 1;
        return;
    case 1:
        switch (p->u24) {
        case 0xE:
            return;
        case 1:
            if (p->u60 < D_8014FD88 && func_8012E040(p->u20) != 0 && D_8015A6F0->u48 == 0xB) {
                s0 = 0x3E8;
                if (D_8015A6F0->u82 & 0x101) s0 = 0x1F4;
                if (func_8012E040(s0) != 0) func_800FCEB4(0x15);
                else if (s0 < 0x2EE) func_800FCEB4(0x2A);
                else func_800FCEB4(0x2B);
            } else func_800FCEB4(0);
            break;
        default:
            func_800FCEB4(0);
            break;
        }
    }
}
