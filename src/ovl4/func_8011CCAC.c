#include "common.h"

typedef struct Man {
    char pad0[0x2C4];
    f32 unk2C4[4];
} Man;

/* adds to one of the man's values, not below 0 */
void func_8011CCAC(Man *man, s32 n, f32 add) {
    man->unk2C4[n] += add;
    if (man->unk2C4[n] < 0.0) {
        man->unk2C4[n] = 0.0f;
    }
}
