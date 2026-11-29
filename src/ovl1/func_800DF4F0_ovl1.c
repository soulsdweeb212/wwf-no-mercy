#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} UnkDF28C;

UnkDF28C *func_800DF28C_ovl1(s32);
void func_8000A1BC(s32);

s32 func_800DF4F0_ovl1(s32 arg0) {
    UnkDF28C *p;

    p = func_800DF28C_ovl1(arg0);
    if (p == NULL) {
        p = func_800DF28C_ovl1(-1);
        if (p == NULL) {
            func_8000A1BC(arg0);
            return 0;
        }
        p->unk0 = arg0;
        p->unk4 = arg0;
        p->unk8 = 2;
        p->unkC |= 2;
    } else {
        p->unk8++;
    }
    return p->unk4;
}
