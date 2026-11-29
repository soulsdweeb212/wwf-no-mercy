#include "common.h"

typedef struct { char pad0[0xE]; u16 unkE; char pad1[0x10]; int unk20; int unk24; } P;
typedef struct { char pad[0x82]; u16 unk82; } Q;
extern P *D_8015A6F0;
extern Q *D_8016B8E8;
void func_800FCEB4(int);
f32 func_80107584(void *);
s32 func_8012E040(s32);

void func_8010257C(void) {
    int a;
    int t;
    if (func_8012E040((s32)((f32)D_8015A6F0->unk20 * func_80107584(D_8015A6F0))) != 0 && func_8012E040(0x384) != 0) {
        if (func_8012E040(0x1F4) != 0) {
            D_8015A6F0->unkE = 0x4000;
        } else {
            D_8015A6F0->unkE = 0x8000;
        }
    }
    t = D_8015A6F0->unk24;
    if (t != 3) {
        a = 0;
        if (t == 2 && (D_8016B8E8->unk82 & 1)) {
            a = func_8012E040(0x1F4) ? 0x6B : 0x6C;
        }
        func_800FCEB4(a);
    }
}
