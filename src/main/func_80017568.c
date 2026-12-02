#include "common.h"

s32 func_8000367C(s16, s32, s32, s32, s32);
s16 func_80003734(s32);
void func_8001749C();
void func_80027884(s32, s32);
extern s16 D_80048238[];
extern s32 D_800484E8;
extern s16 D_800484F4;
extern s32 D_80076280[];
extern s32 D_80076558[];
extern s16 D_800A8968;

void func_80017568(s16 arg0) {
    s16 sound;
    s32 handle;
    s32 volume;

    if (D_800A8968 < 0x14) {
        volume = 0x80;
    } else {
        volume = (-(D_800A8968 == 0x14) & 0x70) | 0x50;
    }
    if (arg0 > 0) {
        sound = D_80048238[arg0];
        if (sound >= 0) {
            if (sound == 0x46) {
                if (D_800484E8 < 0) {
                    D_80076558[D_800484F4] = func_8000367C(0x46, 0x80, 0x80, 0, -1);
                    func_80027884(D_80076558[D_800484F4], volume);
                    D_800484E8 = 0x14;
                    D_800484F4 = (s16)(D_800484F4 + 1) % 3;
                }
            } else {
                if (func_80003734(D_80076280[sound]) != 1) {
                    handle = func_8000367C(sound, 0x80, 0x80, 0, -1);
                    D_80076280[sound] = handle;
                    func_80027884(handle, volume);
                }
            }
        }
    } else {
        func_8001749C();
    }
}
