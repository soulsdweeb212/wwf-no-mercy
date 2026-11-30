#include "common.h"

u8 *func_8000B530(s32 id, s32 costume);
u8 *func_8000B5E8(s32 id);
void bcopy(void *src, void *dst, s32 n);

void func_80135168_ovl5(s32 a, s32 b) {
    u8 costume[0x4E];
    u8 info[0xD8];
    s32 i;

    for (i = 0; i < 4; i++) {
        bcopy(func_8000B530(a, i), costume, 0x4E);
        bcopy(func_8000B530(b, i), func_8000B530(a, i), 0x4E);
        bcopy(costume, func_8000B530(b, i), 0x4E);
    }
    bcopy(func_8000B5E8(a), info, 0xD8);
    bcopy(func_8000B5E8(b), func_8000B5E8(a), 0xD8);
    bcopy(info, func_8000B5E8(b), 0xD8);
}
