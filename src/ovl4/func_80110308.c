#include "common.h"

typedef struct {
    char p0[0x82];
    u16 f82;
    char p84[0x48];
    s16 fCC;
    char pCE[0x2E];
    f32 fFC;
    char p100[4];
    f32 f104;
    char p108[4];
    s32 f10C;
} S;
extern s32 D_8014D1E8[];
extern f64 D_80150868;
extern f64 D_80150870;
extern f64 D_80150878;
s32 func_8012E0DC(s32);
s32 func_8012E294(s32, s32);

s32 func_80110308(S *a) {
    s32 r;
    if (a->f82 & 1) {
        r = 0;
        switch (a->fCC) {
        case 0:
            if (D_80150868 < a->f104) r = 1;
            break;
        case 1:
            if (D_80150870 < a->fFC) r = 1;
            break;
        case 2:
            if (a->f104 < D_80150878) r = 1;
            break;
        case 3:
            if (a->fFC < D_80150878) r = 1;
            break;
        }
        if (r) {
            if (func_8012E0DC(func_8012E294(D_8014D1E8[a->fCC], a->f10C)) < 0x3C7) {
                return 1;
            }
        }
    }
    return 0;
}
