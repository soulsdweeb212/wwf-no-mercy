#include "common.h"

typedef struct {
    u8 pad0[0x260];
    s32 unk260;
    u8 pad264[0xB4];
} Man;

extern Man *D_80106128;
extern s32 D_80104CD0;
extern s16 D_80105B1E[];

void func_8011AF08_ovl3(s32 arg0) {
    Man *man = &D_80106128[arg0];

    man->unk260 = D_80104CD0 + D_80105B1E[arg0 * 8];
}
