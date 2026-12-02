#include "common.h"

typedef struct Game {
    char pad0[0x104];
    s32 unk104;
} Game;

extern Game D_800A9478;

void func_8010AC98_ovl3();
s32 func_8010ACD4_ovl3(s32);
u8 *func_8011298C_ovl3(u8 *, u8 *);

void func_8010AD64_ovl3(s32 arg0) {
    if (D_800A9478.unk104 & 2) {
        func_8011298C_ovl3(func_8010ACD4_ovl3(arg0 * 2), func_8010ACD4_ovl3((arg0 * 2) | 1));
        return;
    }
    func_8010AC98_ovl3();
}
