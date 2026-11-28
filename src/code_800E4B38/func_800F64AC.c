#include "common.h"

typedef struct { u8 pad[0x40]; s16 f40; s16 f42; s32 pad44; s32 f48; s16 f4C; } S4C;
extern S4C *D_8015A6F0;
extern s8 D_80159510, D_80159624, D_8015A6F4, D_80162A78;

s32 func_800F64AC(void) {
    if (D_8015A6F0->f48 == 0xF) {
        if (D_8015A6F0->f4C >= 100) {
            if (D_80162A78 == 2) goto yes;
        } else {
            if (D_8015A6F4 == 2) goto yes;
        }
    } else {
        if (D_8015A6F0->f4C >= 100) {
            if (D_80159624 == 2) goto yes;
        } else {
            if (D_80159510 == 2) goto yes;
        }
    }
    return 0;
yes:
    return 1;
}
