#include "common.h"

typedef struct Obj {
    char pad0[2];
    u8 unk2;
} Obj;

extern Obj *D_8009EDA0;

s32 func_8013CC1C_ovl3(void) {
    return -(D_8009EDA0->unk2 == 1) | 0x200;
}
