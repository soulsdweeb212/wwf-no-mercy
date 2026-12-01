#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Rect;

extern Rect D_8014E224[];

void func_8011E804_ovl3(u8 arg0, s32 *arg1) {
    Rect *r = &D_8014E224[arg0];

    arg1[0] = r->unk0;
    arg1[1] = r->unk2;
    arg1[2] = r->unk4;
    arg1[3] = r->unk6;
}
