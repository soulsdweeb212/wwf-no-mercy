#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} Entry;
Entry *func_800DF2C8_ovl1(s32);
Entry *func_800DF344_ovl1(s32, s32);

s32 func_800DF3BC_ovl1(s32 arg0, s32 arg1) {
    Entry *e;

    if (arg0 != -1) {
        if (arg0 < 0) {
            e = func_800DF344_ovl1(arg0, arg1 & 0xFFFF);
        } else {
            e = func_800DF2C8_ovl1(arg0);
        }
        if (e != NULL && !(e->unkC & 1)) {
            e->unk8++;
            return e->unk4;
        }
    }
    return 0;
}
