#include "common.h"

typedef struct Ent {
    char pad0[0x2B8];
    s8 unk2B8;
} Ent;

extern s16 D_8015C8EC;

void func_8011E510_ovl2();

void func_8011E5A4_ovl2(Ent *ent) {
    func_8011E510_ovl2();
    if (D_8015C8EC != 0) {
        ent->unk2B8 = 0;
    }
}
