#include "common.h"

typedef struct {
    char pad0[0x14];
    s32 unk14;
    char pad18[0x94 - 0x18];
    u16 unk94;
    char pad96[0xF1 - 0x96];
    u8 unkF1;
    char padF2[0x358 - 0xF2];
} Man;
extern s32 D_80097EC0;
extern s32 D_800A9950;
extern s32 D_80159210;
extern s32 D_80159214;
extern Man D_80159990[];

s32 func_8011723C(s32 arg0) {
    s32 i;
    s32 n;

    D_80159990[arg0].unk94 |= 1;
    if (D_80097EC0 & 0x3B000) {
        return 1;
    }
    if (D_80097EC0 & 0x4000) {
        if (((D_800A9950 & 0x100000) || (D_80097EC0 & 0x400000)) & (arg0 == 0)) {
            return 1;
        }
        if (D_80097EC0 & 0x4000000) {
            n = 0;
            for (i = 0; i < 4; i++) {
                if (D_80159990[i].unkF1 & 4) {
                    n++;
                }
            }
            if (n < 3) {
                return 0;
            }
            n = 0;
            for (i = 0; i < 4; i++) {
                if (!(D_80159990[i].unk94 & 1) || (D_80159990[i].unkF1 & 1) || D_80159990[i].unk14 == 0xA3) {
                    n++;
                }
            }
            if (!(D_80159990[arg0].unkF1 & 4)) {
                return 0;
            }
            if (n < 2) {
                return 1;
            }
        } else {
            if (D_80159214 < D_80159210) {
                return 0;
            }
            n = 0;
            for (i = 0; i < 4; i++) {
                if (!(D_80159990[i].unk94 & 1)) {
                    n++;
                }
            }
            if (n < 2) {
                return 1;
            }
        }
    }
    return 0;
}
