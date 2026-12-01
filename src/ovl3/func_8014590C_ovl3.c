#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} Row;

void bcopy(void *, void *, s32);

/* swaps two rows */
void func_8014590C_ovl3(Row *arg0, Row *arg1) {
    Row tmp;

    bcopy(arg0, &tmp, sizeof(Row));
    bcopy(arg1, arg0, sizeof(Row));
    bcopy(&tmp, arg1, sizeof(Row));
}
