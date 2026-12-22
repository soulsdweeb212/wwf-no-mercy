#include "common.h"

typedef struct {
    u8 pad0[0x34];
    s32 unk34;
    s8 unk38;
} S800AA050;

typedef struct {
    u8 pad0[0x104];
    s32 unk104;
    s16 unk108;
    s16 unk10A;
} Game;

extern Game D_800A9478;
extern S800AA050 D_800AA050;
#ifdef TARGET_PC
/* PC: D_80158158 is byte 4 of D_80158154 (port_decls.h, s8 [6]; pc_rules 3.8). */
#define D_80158158 (D_80158154[4])
#else
extern s8 D_80158158;
#endif

s32 func_8012E2F4_ovl3(s32);

s32 func_8013B988_ovl3(s32 arg0) {
    if ((arg0 & 0xFFFF) == 0x850F) {
        D_800AA050.unk34 = -1;
    } else {
        D_800AA050.unk34 = arg0 & 0xF;
    }
    D_80158158 = D_800AA050.unk34;
    if ((D_800A9478.unk104 & 0x10000) && D_800A9478.unk10A >= 5) {
        return func_8012E2F4_ovl3(0);
    }
    return 0x1A;
}
