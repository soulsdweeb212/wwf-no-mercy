#include "common.h"

typedef struct { s16 a; u8 pad[0x47]; u8 f; u8 pad2[0x358-0x4A]; } E;
extern E D_80159A30[];
u8 func_801162C8(void) {
    u8 r = 0;
    s32 i;
    for (i = 3; i >= 0; i--) {
        r <<= 1;
        if (D_80159A30[i].a != -1) {
            if (!(D_80159A30[i].f & 8)) {
                if (D_80159A30[i].f & 0x10) {
                    r |= 1;
                }
            }
        }
    }
    return r;
}
