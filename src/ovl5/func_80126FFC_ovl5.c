#include "common.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 name[0x20];
    u8 count;
} Group; /* 0x23 bytes */

extern Group D_80147D20[];

s32 func_80126FFC_ovl5(s32 arg0, s32 arg1, s32 arg2) {
    Group *p = D_80147D20;
    s32 n = 0;

    while (p->unk0 != arg0 || p->unk1 != arg1) {
        n += p->count;
        p++;
    }
    return n + arg2;
}
