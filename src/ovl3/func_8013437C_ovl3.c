#include "common.h"

typedef struct Part {
    char pad0[0x62];
    s16 unk62;
    char pad64[0x24];
} Part;                                 /* 0x88 */

extern Part *D_80159BD4;

void func_80134314_ovl3(s32);

void func_8013437C_ovl3(void) {
    s32 i;
    Part *part;

    part = D_80159BD4;
    for (i = 0; i < 4; i++, part++) {
        part->unk62 = 1;
        func_80134314_ovl3(i);
    }
}
