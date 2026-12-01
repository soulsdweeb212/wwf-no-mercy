#include "common.h"

typedef struct {
    u8 pad0[0x4A];
    u16 unk4A;
} Part;

/* Both arms are equal; the test is gone from the code, but it took v0, so which field it read is a guess. */
void func_8012CED4_ovl3(s32 *arg0, Part *arg1) {
    s32 g;

    g = *arg0;
    if (arg1->unk4A & 1) {
        *arg0 = g;
        return;
    }
    *arg0 = g;
}
