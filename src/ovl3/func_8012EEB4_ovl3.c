#include "common.h"

typedef struct {
    u8 pad0[0x112];
    s16 unk112;
} Game;

typedef struct {
    u8 pad0[0x1C4];
    s32 unk1C4;
} Match;

extern Game D_800A9478;
extern Match D_800A8788;
extern s16 D_800457A4;
extern s32 D_80097EC0;

void func_8012EF7C_ovl3(void);
void func_8012F47C_ovl3(s32);
void func_80135EE8_ovl3(void);
s32 func_8012EE3C_ovl3(void);
s32 func_80130718_ovl3(void);
s32 func_80130888_ovl3(void);

s32 func_8012EEB4_ovl3(void) {
    s32 r = D_800457A4;

    func_8012EF7C_ovl3();
    if (D_800A9478.unk112 == 2) {
        if (D_800A8788.unk1C4 & 0x80) {
            func_8012F47C_ovl3(4);
            return r;
        }
        func_80135EE8_ovl3();
        D_80097EC0 &= ~0x08000000;
        r = func_8012EE3C_ovl3();
    } else if (D_800A9478.unk112 >= 3) {
        r = func_80130718_ovl3();
        if (D_800A8788.unk1C4 & 0x80) {
            r = func_80130888_ovl3();
        }
    }
    return r;
}
