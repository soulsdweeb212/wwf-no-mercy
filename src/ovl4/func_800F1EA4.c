#include "common.h"

typedef struct Brain { /* 0xB0 bytes, D_801596C0[man] */
    u8 pad0[0x20];
    s32 unk20;
    u8 pad24[0x24];
    s32 unk48;
    u8 pad4C[0x14];
    f32 unk60;
    u8 pad64[4];
    f32 unk68;
    u8 pad6C[0x10];
    f32 unk7C;
    u8 unk80;
    u8 pad81;
    u16 unk82;
} Brain;

typedef struct Man { /* 0x358 bytes, D_80159990[] */
    u8 pad0[0x78];
    s32 unk78;
    u8 pad7C[4];
    u16 unk80;
    u16 unk82;
    u8 pad84[0x6A];
    u8 unkEE;
    u8 unkEF;
} Man;

typedef struct Choice {
    s16 limit;
    s16 handler;
    u8 unk4;
    u8 unk5;
} Choice;

extern Choice D_801452F4[];
extern Choice D_80145318[];
extern Choice D_80145330[];
extern Choice D_80145348[];
extern s16 D_80145354[];
extern Man *D_80159618;
extern Brain *D_8015A6F0;
extern Man *D_8016B8E8;
extern s8 D_8016B93C;
extern s8 D_8016B9E0;

s32 func_8012E040(s32);
void func_800FCEB4(s32);
void func_800FCFA4(Choice *);
void func_800F25D4(void);
void func_800F2968(s32);
void func_800F6D30(void);
void func_800F6FA4(void);
void func_800F7318(void);
void func_800F7400(void);
void func_800F7508(void);
s32 func_800F87A8(void);
void func_800F89D0(void);
void func_800F9E40(void);

void func_800F1EA4(void) {
    s32 chance;

    if (D_8015A6F0->unk60 < 170.0) {
        if (D_8016B8E8->unkEF & 1) {
            switch (D_8016B9E0) {
            case 2:
                if (!(D_8015A6F0->unk82 & 0x100)) {
                    break;
                }
            case 3:
                if (D_80159618->unk80 & 1) {
                    func_800FCEB4(0x20);
                    return;
                }
                if (func_8012E040(D_8015A6F0->unk20)) {
                    if (D_8015A6F0->unk48 == 0xF) {
                        if (D_8015A6F0->unk68 > D_8015A6F0->unk7C) {
                            func_800FCEB4(0x30);
                        } else {
                            func_800FCEB4(0x16);
                        }
                    } else if (func_8012E040(700)) {
                        func_800FCEB4(9);
                    } else {
                        func_800FCEB4(6);
                    }
                } else if (func_8012E040(D_8015A6F0->unk20)) {
                    func_800FCEB4(0x29);
                } else {
                    func_800FCEB4(0x20);
                }
                return;
            }
        }
        switch (D_8015A6F0->unk48) {
        case 2:
            break;
        case 0xF:
            func_800F89D0();
            break;
        case 0x10:
        case 0x13:
        case 0x16:
        case 0x17:
            func_800F9E40();
            break;
        case 0x11:
            func_800F7318();
            break;
        case 0x12:
            func_800F7400();
            break;
        case 0x18:
            func_800F7508();
            break;
        case 8:
        case 0xB:
            chance = D_8015A6F0->unk20;
            if (D_8015A6F0->unk48 == 0xB) {
                if (D_80159618->unk78 & 0x44) {
                    chance *= 1.2;
                } else {
                    chance *= 0.8;
                }
            }
            if (func_8012E040(chance)) {
                if (D_8015A6F0->unk48 == 0xB) {
                    func_800F6D30();
                } else {
                    func_800F6FA4();
                }
            } else if (func_8012E040(D_8015A6F0->unk20)) {
                func_800FCFA4(D_801452F4);
            } else {
                func_800FCEB4(0x29);
            }
            break;
        case 0x2D:
            func_800FCEB4(0x20);
            break;
        default:
            if (D_8015A6F0->unk82 & 2) {
                func_800FCFA4(D_80145330);
            } else if (D_80159618->unk80 & 1) {
                func_800FCEB4(0x20);
            } else {
                func_800F25D4();
            }
            break;
        }
        return;
    }
    if (D_80159618->unk80 & 1) {
        if (func_8012E040(D_8015A6F0->unk20)) {
            func_800FCEB4(0x30);
        } else {
            func_800FCEB4(0x20);
        }
        return;
    }
    if (D_8016B8E8->unkEF & 1) {
        switch (D_8016B9E0) {
        case 2:
            if (!(D_8015A6F0->unk82 & 0x100)) {
                break;
            }
        case 3:
            if (D_8015A6F0->unk48 == 0xF) {
                func_800FCEB4(0x30);
            } else if (func_8012E040(D_8015A6F0->unk20)) {
                func_800FCEB4(0xA);
            } else {
                func_800FCFA4(D_80145318);
            }
            return;
        }
    }
    if (func_8012E040(D_8015A6F0->unk20)) {
        switch (D_8015A6F0->unk48) {
        case 2:
            return;
        case 0xF:
        case 0x10:
        case 0x13:
            if (D_8016B8E8->unkEE & 2) {
                func_800FCEB4(0x32);
                return;
            }
            if ((D_8016B8E8->unk82 & 1) && func_800F87A8()) {
                return;
            }
            func_800FCEB4(0x30);
            break;
        case 0x11:
        case 0x16:
        case 0x17:
            func_800F7318();
            return;
        case 0x12:
            func_800F7400();
            return;
        case 0x18:
            func_800F7508();
            return;
        case 8:
        case 0xB:
            chance = D_8015A6F0->unk20;
            if (D_8015A6F0->unk48 == 0xB) {
                if (D_80159618->unk78 & 0x44) {
                    chance *= 1.2;
                } else {
                    chance *= 0.8;
                }
            }
            if (func_8012E040(chance)) {
                if (D_8015A6F0->unk48 == 0xB) {
                    func_800F6D30();
                } else {
                    func_800F6FA4();
                }
                return;
            }
        default:
            if (D_8015A6F0->unk82 & 2) {
                func_800FCFA4(D_80145330);
                return;
            }
            break;
        }
    }
    if (func_8012E040(D_8015A6F0->unk20) && func_8012E040(D_80145354[D_8016B93C]) && func_8012E040(100)) {
        func_800F2968(1);
        return;
    }
    if (D_8016B8E8->unkEE & 6) {
        func_800FCFA4(D_80145348);
    } else {
        func_800FCFA4(D_80145318);
    }
}
