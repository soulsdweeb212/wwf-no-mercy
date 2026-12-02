#include "common.h"

typedef struct Part {
    char pad0[0x529];
    u8 unk529;
} Part;

extern Part *D_8015ABAC;

void func_80141D0C_ovl3(s32, s32);

void func_80141EA4_ovl3(s32 arg0) {
    func_80141D0C_ovl3(D_8015ABAC->unk529, arg0);
}
