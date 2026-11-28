#include "common.h"

typedef struct {
    s32 flags;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    u8 pad1C[0x30 - 0x1C];
    f32 f30;
    s32 f34;
    s32 f38;
    s32 f3C;
    s32 f40;
    s32 f44;
    u8 pad48[0x74 - 0x48];
    s32 f74;
    s32 f78;
    u8 pad7C[0x94 - 0x7C];
    s32 f94;
    u8 pad98[0x9A - 0x98];
    u16 f9A;
    u16 f9C;
    u8 pad9E[0xAA - 0x9E];
    u16 fAA;
    u8 padAC[0xC3 - 0xAC];
    u8 fC3;
    u8 padC4[0xC9 - 0xC4];
    u8 fC9;
    u8 padCA[0xCE - 0xCA];
    u8 fCE;
    u8 padCF[0xD4 - 0xCF];
    u8 fD4;
    u8 fD5;
    u8 padD6[0x13C - 0xD6];
} MusChannel;

typedef struct {
    u8 pad[0x1C];
} MusVoice;

void func_80027EB8(void *);
void func_800282C0(MusChannel *, s32);
void func_8002880C(MusChannel *, s32);
void func_80028888(MusChannel *, s32);
void func_800289F0(MusChannel *, s32, f32);
void func_80028B6C(MusChannel *);
void func_80028D64(MusChannel *);
f32 func_80028E1C(MusChannel *);
f32 func_80028E74(MusChannel *);
void func_80028ED8(MusChannel *);
void func_80028F9C(MusChannel *);
void func_8002E1F0(MusVoice *);
extern s32 D_8008D284;
extern MusVoice *D_8008D288;
extern MusChannel *D_8008D28C;
extern s32 D_8008D298;
extern s32 D_8008D2C4;
extern s32 D_8008D2C8;
extern s32 D_8008D2CC;
extern u8 (*D_8008D2D0)[8];

s32 func_80027FD0(void) {
    MusChannel *ch;
    s32 i;
    f32 f;

    while (D_8008D2C4 != D_8008D2C8) {
        func_80027EB8(D_8008D2D0[D_8008D2C4]);
        if (++D_8008D2C4 == D_8008D2CC) {
            D_8008D2C4 = 0;
        }
    }
    for (i = -4, ch = D_8008D28C; i < D_8008D284 - 4; i++, ch++) {
        if (ch->f4 == 0) {
            continue;
        }
        if (ch->flags & 1) {
            continue;
        }
        if (ch->f8 != 0) {
            func_8002880C(ch, i);
        }
        ch->fC += ch->f9C;
        if (ch->f9A != 0x7FFF) {
            while (ch->f3C - ch->fC < 0) {
                if (ch->f4 == 0) {
                    break;
                }
                func_800282C0(ch, i);
            }
            if (ch->f4 == 0) {
                continue;
            }
        }
        if (ch->f38 != 0 && ch->f14 - ch->fC < 0) {
            func_80028ED8(ch);
        }
        if (ch->f34 != 0 && ch->f18 - ch->fC < 0) {
            func_80028F9C(ch);
        }
        if (ch->f10 != -1 && --ch->f10 == -1) {
            ch->f38 = 0;
            ch->f34 = 0;
            ch->f74 = 0;
            ch->f78 = 0;
            ch->f44 = 0;
            ch->f8 = 0;
            ch->f4 = 0;
            if (ch->fC9 != 0) {
                ch->fC9 = 0;
                func_8002E1F0(&D_8008D288[i]);
            }
        }
        if (ch->fC9 != 0) {
            if (ch->fC3 != 0) {
                func_80028B6C(ch);
            }
            if (ch->fD4 != 0 && ch->f94 - ch->fC < 0) {
                func_80028D64(ch);
            }
            f = ch->f30;
            if (ch->fD5 != 0) {
                f += func_80028E74(ch);
            }
            if (ch->fCE != 0) {
                f += func_80028E1C(ch);
            }
            if (ch->f8 == 0) {
                func_800289F0(ch, i, f);
                func_80028888(ch, i);
            }
        }
        ch->fAA = (u32)(ch->fC - ch->f40) >> 8;
    }
    return D_8008D298;
}
