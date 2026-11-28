#include "common.h"

typedef struct { s32 f0; s32 pad4[2]; s16 fC; s16 fE; u8 pad10[0x14]; s32 f24; } A;
typedef struct { u8 pad[0x78]; s32 f78; } B;
extern A *D_8015A6F0;
extern B *D_8016B8E8;
void func_800FCEB4(s32);

void func_8010A9F4(void) {
    if (D_8015A6F0->f24 == 0xD && (D_8016B8E8->f78 & 0x80)) {
        if (D_8015A6F0->f0 == 0x6F) {
            D_8015A6F0->fC = D_8015A6F0->fE = 4;
        } else {
            D_8015A6F0->fC = D_8015A6F0->fE = 8;
        }
    } else {
        func_800FCEB4(0);
    }
}
