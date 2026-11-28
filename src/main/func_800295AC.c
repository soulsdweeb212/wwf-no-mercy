#include "common.h"

typedef struct {
    char pad0[4];
    s32 f4;
    char pad1[0x40];
    s32 f48;
    char pad2[0x28];
    s32 f74;
    s32 f78;
    char pad3[4];
    s32 f80;
    char pad4[0x13C - 0x84];
} Slot;
typedef struct {
    char pad[0xC];
    s32 **fC;
} Arg;
extern s32 D_8008D284;
extern Slot *D_8008D28C;
extern Slot *D_8008D290;

s32 func_800295AC(Arg *arg0, s32 arg1) {
    s32 i;
    s32 idx;
    s32 min;
    Slot *s;

    if (arg1 < 0) {
        for (i = 0, s = D_8008D28C; i < 4; i++, s++) {
            if (s->f4 == 0) {
                return i;
            }
        }
    }
    for (i = 4, s = D_8008D290; i < D_8008D284; i++, s++) {
        if (s->f4 == 0) {
            return i;
        }
    }
    for (i = 4, s = D_8008D290, min = 0x7FFFFFFF, idx = 3; i < D_8008D284; i++, s++) {
        if (s->f78 != 0 && s->f48 <= min) {
            min = s->f48;
            idx = i;
        }
    }
    if (idx >= 4) {
        return idx;
    }
    for (i = 4, s = D_8008D290; i < D_8008D284; i++) {
        if (s->f78 == 0 && s->f74 != (s32)arg0) {
            return i;
        }
    }
    for (i = 4, s = D_8008D290; i < D_8008D284; i++, s++) {
        if (s->f74 == (s32)arg0 && (s32)arg0->fC[arg1] == s->f80) {
            return i;
        }
    }
    return arg1 % (D_8008D284 - 4) + 4;
}
