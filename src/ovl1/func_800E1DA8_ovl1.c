#include "common.h"

typedef struct {
    s16 v;
    s16 t;
} Key;

typedef struct {
    Key **unk0;
    u16 unk4;
    u16 unk6;
} Entry;

void func_800DECC0_ovl1(Key *, s32, u8 *);
s32 func_800E17C0_ovl1(Key *);
s32 func_800E1C2C_ovl1(s32);
extern Entry *D_80104470;
extern s32 D_801044D4;
extern s32 D_801044D8;
extern s32 D_801044F8[];
extern s32 D_80104510[];
extern s32 D_80104528[];
extern u8 D_80104560[][0x100];

s32 func_800E1DA8_ovl1(s32 arg0, s32 arg1) {
    Entry *e;
    Key **src;
    s32 fwd;
    s32 back;
    s32 dir;
    s32 i;

    if ((arg0 >= 0) & (arg0 == arg1)) {
        return func_800E1C2C_ovl1(arg1);
    }
    for (i = 0; i < 6; i++) {
        if (D_80104528[i] != 0) {
            return -1;
        }
    }
    if (arg0 >= 0) {
        e = D_80104470;
        fwd = -1;
        back = -1;
        for (i = 0; e[i].unk0 != NULL; i++) {
            if (e[i].unk4 == arg0) {
                if (e[i].unk6 == arg1) {
                    fwd = i;
                }
            }
            if (e[i].unk4 == arg1) {
                if (e[i].unk6 == arg0) {
                    back = i;
                }
            }
        }
        if (fwd < 0) {
            if (back < 0) {
                return -1;
            }
            D_801044D4 = back;
            dir = -1;
        } else {
            D_801044D4 = fwd;
            dir = 1;
        }
        src = D_80104470[D_801044D4].unk0;
        for (i = 0; i < 6; i++) {
            D_80104510[i] = func_800E17C0_ovl1(src[i]);
        }
        if ((D_80104510[0] < 4) & (D_80104510[0] != 2)) {
            return func_800E1C2C_ovl1(arg1);
        }
        for (i = 0; i < 6; i++) {
            if (D_80104510[i] != 2) {
                func_800DECC0_ovl1(src[i], D_80104510[i], D_80104560[i]);
            }
            if (dir > 0) {
                D_801044F8[i] = 0;
            } else {
                D_801044F8[i] = src[i][D_80104510[i] - 1].t;
            }
            D_80104528[i] = dir;
        }
        D_801044D8 = 0;
    }
    return 0;
}
