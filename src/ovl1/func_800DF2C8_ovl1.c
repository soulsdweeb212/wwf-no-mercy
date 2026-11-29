#include "common.h"

typedef struct {
    u32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} Entry;

Entry *func_800DF28C_ovl1(u32);

Entry *func_800DF2C8_ovl1(u32 arg0) {
    Entry *e;

    if (arg0 == 0 || arg0 >= 0x4C03) {
        return NULL;
    }
    if (arg0 == -1) {
        return NULL;
    }
    e = func_800DF28C_ovl1(arg0);
    if (e != NULL) {
        return e;
    }
    e = func_800DF28C_ovl1(-1);
    if (e == NULL) {
        return NULL;
    }
    e->unk0 = arg0;
    e->unk8 = 2;
    e->unkC |= 1;
    return e;
}
