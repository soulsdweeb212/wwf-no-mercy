#include "common.h"

typedef struct Song {
    char pad0[0x10];
    s32 unk10;
} Song;

extern s32 D_8008D2A8;
extern Song *D_8008D2B8;
extern Song *D_8008D2BC;

s32 func_8002985C(void *, s32, s32, s32, s32);

s32 func_80027494(s32 arg0) {
    Song *song;
    s32 ret;

    song = D_8008D2BC;
    if (song == NULL) {
        song = D_8008D2B8;
        if (song == NULL) {
            D_8008D2A8 = 0;
            return 0;
        }
    } else {
        D_8008D2BC = NULL;
    }
    if (D_8008D2A8 == 0) {
        D_8008D2A8 = song->unk10;
    }
    ret = func_8002985C(song, arg0, 0x80, 0x80, -1);
    D_8008D2A8 = 0;
    return ret;
}
