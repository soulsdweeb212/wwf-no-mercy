#include "common.h"

typedef struct { u8 pad[0x14]; s32 f14; s32 f18; u8 pad2[102]; u16 f82; u8 pad3[26]; s16 f9E; u8 pad4[0x308-0xA0]; s16 f308; } S9E;
typedef struct { u32 f0; u8 pad[32]; } E36;
typedef struct { u8 pad[0x60]; E36 e[(19728 - 0x60) / 36]; u8 pad2[19728 - 0x60 - ((19728 - 0x60) / 36) * 36]; } E19728;
extern S9E *D_8016B92C;
extern E19728 D_800AA050[];

s32 func_800F5D9C(void) {
    if (!(D_8016B92C->f82 & 1)) return 0;
    switch (D_8016B92C->f14) {
    case 0x42: case 0x44: case 0x46: case 0x48: case 0x4A:
        if (D_8016B92C->f18 != 5) break;
    case 0x50: case 0x5F:
        if (!(D_800AA050[D_8016B92C->f9E].e[D_8016B92C->f308].f0 & 0x600)) break;
    case 0x4C:
        return 1;
    }
    return 0;
}
