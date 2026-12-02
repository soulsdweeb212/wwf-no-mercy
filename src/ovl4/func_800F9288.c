#include "common.h"

typedef struct {
    s32 unk0;
    char pad4[0x10];
    s32 unk14;
    char pad18[0x34];
    s16 unk4C;
    s16 unk4E;
    s16 unk50;
    char pad52[0x30];
    u16 unk82;
    char pad84[8];
    u16 unk8C;
    char pad8E[0x10];
    s16 unk9E;
    char padA0[0x1E];
    s16 unkBE;
    char padC0[0x29];
    u8 unkE9;
} Wr;
extern struct { char pad[0x80]; s8 unk80; } D_8009FDEC;
extern s32 D_800A9950;
extern f64 D_8014F290, D_8014F298, D_8014F2A0;
extern Wr *D_80159618;
extern Wr *D_8015A6F0;
extern s8 D_8016B718[];
extern Wr *D_8016B8E8;
extern s32 D_8016B930;
s32 func_800F95A0(void);
void func_800FCEB4(s32);
void func_800FD0F0(s32, s32);
s32 func_8012E040(s32);

s32 func_800F9288(void) {
    s32 flag;
    s32 n;
    u16 v;
    u16 w;

    v = D_8015A6F0->unk82;
    if (v & 0x101) {
        if (!(v & 1) && !(D_800A9950 & 0x4000)) {
            return 0;
        }
        if (!(D_800A9950 & 0x20)) {
            return 0;
        }
        if (!(D_8016B8E8->unkE9 & 0x10)) {
            return 0;
        }
        if (!(D_80159618->unkE9 & 0x10)) {
            return 0;
        }
        if (D_8015A6F0->unk4E >= 0x51) {
            return 0;
        }
        flag = 0;
        if ((D_8016B8E8->unk8C & 4) || D_8015A6F0->unk0 == 0x74) {
            flag = 1;
        }
        if (D_8015A6F0->unk4C < 0x1E && (D_8016B8E8->unk8C & 2)) {
            flag = 1;
        }
        if (flag) {
            if (func_800F95A0()) {
                func_800FCEB4(0x18);
                return 1;
            }
            func_800FD0F0(0x6E, 8);
            return 1;
        }
        if (D_8015A6F0->unk4C < 0x28) {
            if (D_8009FDEC.unk80 == 1) {
                n = D_8016B930 * 200;
            } else {
                n = D_8016B930 * 100;
            }
            if (!func_8012E040(n)) {
                return 0;
            }
            if (!((f32)D_8015A6F0->unk50 > D_8014F290) && D_80159618->unkBE < 0x1E && D_80159618->unk14 != 0x2E) {
                return 0;
            }
            if (D_8009FDEC.unk80 == 1) {
                n = D_80159618->unkBE * 20 + D_8016B930 * 50;
            } else {
                n = D_80159618->unkBE * 20 + D_8016B930 * 30;
            }
            if (D_8016B8E8->unk8C & 1) {
                n = n * D_8014F298;
            }
            if (D_8016B718[D_8016B8E8->unk9E] && (D_8016B8E8->unk8C & 2)) {
                n = n * D_8014F2A0;
            }
            if (!func_8012E040(n)) {
                return 0;
            }
            if (func_800F95A0()) {
                func_800FCEB4(0x18);
                return 1;
            }
            func_800FD0F0(0x6E, 8);
            return 1;
        }
    }
    return 0;
}
