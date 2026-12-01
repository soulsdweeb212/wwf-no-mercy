#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} Out;

void func_80116950_ovl3(Out *out, s32 arg1, s32 arg2) {
    out->unk0 = out->unk4 = -1;
    if (arg2 != 0) {
        if (arg1 != 0xF) {
            out->unk0 = 0;
            out->unk4 = 1;
            switch (arg1 & 3) {
            case 1:
                out->unk8 = 2;
                break;
            case 2:
                out->unk8 = 3;
                break;
            default:
                out->unk8 = 1;
                break;
            }
            switch (arg1 & 0xC) {
            case 4:
                out->unkC = 2;
                break;
            case 8:
                out->unkC = 3;
                break;
            default:
                out->unkC = 1;
                break;
            }
        }
    } else {
        out->unk8 = 0;
        out->unkC = 1;
        switch (arg1) {
        case 1:
            out->unk0 = 0;
            out->unk4 = 1;
            break;
        case 2:
            out->unk0 = 1;
            out->unk4 = 0;
            break;
        default:
            out->unk0 = out->unk4 = 2;
            break;
        }
    }
}
