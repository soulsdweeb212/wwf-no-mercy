#include "common.h"

typedef struct {
    char pad0[0x8A];
    u16 unk8A;
    char pad8C[8];
    u16 unk94;
    char pad96[0x14];
    s16 unkAA;
    char padAC[0x358 - 0xAC];
} Man;
typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} Timer;
extern Man D_80159990[];
extern Timer D_8016B8F0[];
extern s32 D_80097EC0;
extern s32 D_80159200;
extern s32 D_80159204;
extern s32 D_80146360[];
extern u8 D_80162A80;

void func_80017780(s16, s16);
void func_800E0158(void);
void func_800E01A4(s16);
void func_800E14C8(void);
void func_80116378(s32);
s32 func_80138E30(Timer *, s32);

void func_801163C4(void) {
    s32 i;

    if (D_80159204 != -1) {
        if (D_80097EC0 & 0x80000) {
            if (!(D_80159990[D_80159204].unk8A & 0x400)) {
                func_800E0158();
                func_80116378(D_80159204);
            }
        } else {
            if (D_80159990[D_80159204].unk8A & 0x400) {
                func_80138E30(&D_8016B8F0[D_80159204], 0x1E);
                if (D_80159200 != D_8016B8F0[D_80159204].unk4) {
                    D_80159200 = D_8016B8F0[D_80159204].unk4;
                    func_800E01A4(D_80159200);
                    if (D_80159990[D_80159204].unkAA < 50) {
                        func_80017780(D_80159204, D_80146360[D_80159200 - 1]);
                    }
                    if (D_80159200 == 3) {
                        D_80159990[D_80159204].unk94 |= 8;
                        func_80116378(D_80159204);
                    }
                }
            } else {
                if (D_8016B8F0[D_80159204].unk4 == 2 && D_8016B8F0[D_80159204].unk8 >= 20) {
                    func_800E14C8();
                    if (D_80159990[D_80159204].unkAA < 50) {
                        func_80017780(D_80159204, 0x49);
                        func_80017780(D_80159204, -1);
                    }
                }
                func_800E0158();
                func_80116378(D_80159204);
            }
            return;
        }
    }
    for (i = 0; i < 4; i++) {
        if (D_80159990[i].unk8A & 0x400) {
            if (D_80097EC0 & 0x80000) {
                D_80159204 = i;
                return;
            }
            if (!(D_80162A80 & 2)) {
                D_80159204 = i;
                return;
            }
        }
    }
}
