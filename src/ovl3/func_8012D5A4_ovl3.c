#include "common.h"

typedef struct {
    s16 unk0;
    u8 pad2[0x32];
} Pak;

typedef struct {
    u8 pad0[0x9A];
    Pak unk9A[7];
} Joy;

extern Joy D_800A3E48;

void func_800E3664_ovl1(void);
s32 func_8000A830(s32, s32);
s32 func_8003D7C0(s32);

s32 func_8012D5A4_ovl3(void) {
    s32 i;

    func_800E3664_ovl1();
    for (i = 0; i < 7; i++) {
        if (D_800A3E48.unk9A[i].unk0 == 0 || (D_800A3E48.unk9A[i].unk0 & 2)) {
            return 0;
        }
    }
    return func_8003D7C0(func_8000A830(0xC00, 0)) == 0;
}
