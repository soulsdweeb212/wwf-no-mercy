#include "common.h"

typedef struct {
    void *unk0;
    u16 unk4;
    s16 unk6;
    u8 pad8[0x130];
} Menu;

extern Menu D_80158360[];

void func_80108550_ovl3(void) {
    s32 i;

    for (i = 0; i < 0x2B; i++) {
        D_80158360[i].unk6 = 0;
    }
}
