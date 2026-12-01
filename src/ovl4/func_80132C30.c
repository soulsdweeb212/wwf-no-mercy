#include "common.h"

typedef struct Man {
    char pad0[0x14];
    s32 unk14;
    char pad18[0x86];
    s16 unk9E;
} Man;

typedef struct Sprite {                 /* func_80138E80's 12-byte record */
    s32 unk0;
    s32 unk4;
    s32 unk8;
} Sprite;

extern s32 D_80159420[4];
extern s32 D_80159430[4];
extern s32 D_80159440[4];
extern Sprite D_8016B8F0[];

/* Button-mash counters of one man. mode 0 clears them; mode 1 counts presses and tells when the limit of his state is
   reached (2 = not yet); mode 2 counts presses in the second counter; mode 3 returns that one. */
s32 func_80132C30(Man *man, s32 buttons, s32 mode) {
    s32 id = man->unk9E;
    s32 limit;

    switch (mode) {
    case 0:
        D_80159420[id] = 0;
        D_80159430[id] = 0;
        D_80159440[id] = 2;
        break;
    case 1:
        if (D_80159440[id] >= 2) {
            if (buttons & 0xC030) {
                D_80159440[id] = 0;
                D_80159420[id]++;
                switch (man->unk14) {
                case 0x45:
                case 0x4B:
                    switch (D_8016B8F0[id].unk4) {
                    case 0:
                        limit = 2;
                        break;
                    case 1:
                        limit = 1;
                        break;
                    case 2:
                        limit = (D_8016B8F0[id].unk8 < 0x10) ? 0 : -1;
                        break;
                    }
                    break;
                case 0x47:
                    limit = 8;
                    break;
                default:
                    limit = 4;
                    break;
                }
                if (D_80159420[id] >= limit) {
                    D_80159420[id] = 0;
                    if (limit == 0) {
                        return 3;
                    }
                    if (limit == -1) {
                        return 4;
                    }
                    return 1;
                }
                return 2;
            }
            return 0;
        }
        D_80159440[id]++;
        break;
    case 2:
        if (buttons & 0xC030) {
            D_80159430[id]++;
            return 2;
        }
        break;
    case 3:
        return D_80159430[id];
    }
    return 0;
}
