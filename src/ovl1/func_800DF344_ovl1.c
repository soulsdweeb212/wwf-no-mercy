#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} Entry;

s32 func_80009F6C(s32, u16);
void func_8000A1BC(s32);
Entry *func_800DF28C_ovl1(s32);

Entry *func_800DF344_ovl1(s32 arg0, u16 arg1) {
    s32 h = func_80009F6C(arg0, arg1);
    Entry *e;

    if (h == 0) {
        return NULL;
    }
    e = func_800DF28C_ovl1(h);
    if (e != NULL) {
        return e;
    }
    e = func_800DF28C_ovl1(-1);
    if (e == NULL) {
        func_8000A1BC(h);
        return NULL;
    }
    e->unk0 = h;
    e->unk4 = h;
    e->unk8 = 2;
    e->unkC |= 2;
    return e;
}
