#include "common.h"

typedef struct Man {
    s32 unk0;
    char pad4[0x10];
    s32 unk14;
    char pad18[0x54];
    s32 unk6C;
    char pad70[0x12];
    u16 unk82;
    char pad84[0xC];
    u16 unk90;
    char pad92[2];
    u16 unk94;
    char pad96[0x53];
    u8 unkE9;
    char padEA[7];
    u8 unkF1;
    char padF2[0x1FC];
    u8 unk2EE;
    char pad2EF[0x69];
} Man;                                  /* 0x358 */

extern Man D_80159990[];
extern s32 D_80097EC0;
extern s32 D_800A9950;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800173C0 */
void func_800173C0(s32);
#endif
s32 func_8011723C(s32);
s32 func_80117438(s32, s32);
void func_80117EB0(Man *, s32);
void func_80118A20(s32 *, s32 *, s32, s32);
void func_80119328(s32 *, s32 *, s32);
void func_8013111C(s32, s32, s32);

s32 func_80116CDC(u16 reason) {
    s32 win[2];
    s32 lose[3];
    s32 i;
    s32 kind;
    s32 who;
    s32 flag;
    s32 ret;

    if (reason == 8) {
        kind = 0x4000;
    }
    if (reason == 0x40) {
        kind = 0x10000;
    }
    if (reason == 0x20) {
        kind = 0x2000;
    }
    if (reason == 0x1000) {
        kind = 0x2000000;
    }
    if (reason == 0x10) {
        kind = 0x80000;
    }
    if (reason == 0x100) {
        kind = 0x800;
    }
    if (reason == 0x200) {
        kind = 0x800000;
    }
    if (reason == 0x400) {
        kind = 0x20000;
    }
    if (reason == 0x800) {
        kind = 0x40000;
    }
    if (kind == 0x800) {
        for (i = 0; i < 4; i++) {
            if (D_80159990[i].unk94 & reason) {
                D_80159990[i].unk94 &= ~reason;
                win[0] = i;
                win[1] = -1;
                lose[0] = -1;
                lose[1] = -1;
                lose[2] = -1;
                func_80118A20(win, lose, kind | 0x400, 0);
                return 1;
            }
        }
        return 0;
    }
    if (kind == 0x80000) {
        for (i = 0; i < 4; i++) {
            if (D_80159990[i].unk94 & reason) {
                break;
            }
        }
        if (i < 4) {
            for (i = 0; i < 4; i++) {
                if ((D_80159990[i].unkE9 & 0x10) && !(D_80159990[i].unk94 & 1)) {
                    if (!(D_80159990[i].unk82 & 3)) {
                        if (!(D_80159990[i].unkF1 & 1) && D_80159990[i].unk14 != 0xA3 && !(D_80159990[i].unk94 & 0x10)) {
                            return 0;
                        }
                    } else if (D_80159990[i].unk2EE == 2) {
                        return 0;
                    }
                }
            }
            for (i = 0; i < 4; i++) {
                if (D_80159990[i].unk94 & reason) {
                    win[0] = D_80159990[i].unk0;
                    win[1] = -1;
                    lose[0] = i;
                    lose[1] = -1;
                    lose[2] = -1;
                    func_80119328(win, lose, kind);
                }
            }
            who = -1;
            flag = 0;
            for (i = 0; i < 4; i++) {
                if (D_80159990[i].unk94 & reason) {
                    D_80159990[i].unk90 = D_80159990[i].unk94;
                    D_80159990[i].unk94 &= ~reason;
                    win[0] = D_80159990[i].unk0;
                    win[1] = -1;
                    lose[0] = i;
                    lose[1] = -1;
                    lose[2] = -1;
                    func_80118A20(win, lose, kind, 0);
                    who = i;
                    if (((D_80097EC0 & 0x4000) && (D_800A9950 & 0x100000) && i == 0) || ((D_80097EC0 & 0x400000) && i == 0)) {
                        flag = 1;
                    }
                }
            }
            if (who != -1 && (flag == 1 || func_8011723C(who))) {
                ret = func_80117438(0x80000, flag);
                if (ret == 1) {
                    func_800173C0(1);
                }
                return ret;
            }
        }
        return 0;
    }
    if (kind == 0x800000) {
        for (i = 0; i < 4; i++) {
            if (D_80159990[i].unk94 & reason) {
                func_80117438(0x800000, 0);
                func_800173C0(1);
                return 1;
            }
        }
        return 0;
    }
    for (i = 0; i < 4; i++) {
        if (D_80159990[i].unk94 & reason) {
            D_80159990[i].unk90 = D_80159990[i].unk94;
            D_80159990[i].unk94 &= ~reason;
            if (kind == 0x20000) {
                win[0] = D_80159990[i].unk6C;
            } else {
                win[0] = D_80159990[i].unk0;
            }
            if (D_800A9950 & 0x80000) {
                if (kind == 0x20000) {
                    func_80117EB0(NULL, win[0]);
                } else {
                    D_80159990[i].unk94 |= 1;
                    func_80117EB0(&D_80159990[i], win[0]);
                }
            } else {
                win[1] = -1;
                lose[0] = i;
                lose[1] = -1;
                lose[2] = -1;
                if (func_8011723C(i)) {
                    func_80118A20(win, lose, kind | 0x400, 1);
                    if (kind != 0x2000000) {
                        func_8013111C(win[0], lose[0], kind);
                    }
                    return 1;
                }
                func_80118A20(win, lose, kind, 1);
            }
        }
    }
    return 0;
}
