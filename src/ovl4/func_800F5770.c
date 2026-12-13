#include "common.h"

typedef struct Vec3 {
    f32 x, y, z;
} Vec3;

typedef struct Brain { /* 0xB0 bytes, D_801596C0[man] */
    u8 pad0[0x42];
    s16 unk42;
    u8 pad44[0x20];
    s32 unk64;
    f32 unk68;
    u8 pad6C[0x14];
    u8 unk80;
    u8 pad81;
    u16 unk82;
} Brain;

typedef struct Man { /* 0x358 bytes, D_80159990[] */
    u8 pad0[0x14];
    s32 unk14;
    u8 pad18[0x48];
    s32 unk60;
    u8 pad64[0x1C];
    u16 unk80;
    u16 unk82;
    u8 pad84[0x12];
    u16 unk96;
    u8 pad98[6];
    s16 unk9E;
    u8 padA0[0xA];
    s16 unkAA;
    u8 padAC[0x3D];
    u8 unkE9;
    u8 padEA[0x36];
    Vec3 unk120;
} Man;

extern s32 D_800A9950;
extern Man *D_80159618;
extern Vec3 D_80159674;
extern Brain *D_8015A6F0;
extern Man *D_8016B71C;
extern Man *D_8016B720;
extern Man *D_8016B8E8;
extern Man *D_8016B92C;

void func_800F2968(s32);
void func_800F559C(void);
s32 func_800F5D9C(void);
s32 func_800F609C(s32, s32, s32);
void func_800FCEB4(s32);
s32 func_800FD128(Man *);
s32 func_8012E040(s32);
s32 func_8012E0DC(s32);
s32 func_8012E294(s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EA74 and func_8012EA9C */
f32 func_8012EA74(Vec3 *, Vec3 *);
s32 func_8012EA9C(Vec3 *, Vec3 *);
#endif
s32 func_8012EC28(Vec3 *);
s32 func_80138B14(s32);

s32 func_800F5770(void) {
    s32 corner = func_800FD128(D_8016B92C);
    s32 side = func_8012EC28(&D_8016B92C->unk120);
    s32 place = func_800F609C(D_8016B92C->unk82, corner, side);
    Man *man;

    switch (place) {
    case 0:
        break;
    case 2:
    case 3:
    case 4:
        if (D_8016B8E8->unk96 & 0xC0) {
            if (D_8016B8E8->unk96 & 0x40) {
                if (D_8016B92C->unk14 == 0x7F || D_8016B92C->unk14 == 0x81) {
                    return 0;
                }
                if (D_80159618->unk80 & 0x80) {
                    if (place == 4) {
                        func_800FCEB4(0x28);
                        return 1;
                    }
                    func_800F559C();
                    return 1;
                }
                switch (place) {
                case 2:
                    if (D_8015A6F0->unk82 & 0x101) {
                        if (D_8015A6F0->unk68 > 170.0) {
                            if (func_8012E0DC(func_8012E294(func_8012EA9C(&D_8016B8E8->unk120, &D_8016B92C->unk120), D_8015A6F0->unk64)) < 0x200) {
                                func_800FCEB4(0x29);
                            } else {
                                func_800F2968(1);
                            }
                        } else if (func_8012E040(500)) {
                            func_800FCEB4(6);
                        } else {
                            func_800FCEB4(1);
                        }
                    } else if (func_8012E040(650)) {
                        func_800FCEB4(0x27);
                    } else {
                        func_800FCEB4(0x29);
                    }
                    break;
                case 4:
                    if (D_8015A6F0->unk42 != side) {
                        func_800FCEB4(0x28);
                        return 1;
                    }
                case 3:
                    if (D_8015A6F0->unk82 & 0x100) {
                        if (D_8015A6F0->unk68 > 170.0) {
                            func_800F2968(1);
                        } else if (func_8012E040(500)) {
                            func_800FCEB4(6);
                        } else {
                            func_800FCEB4(1);
                        }
                    } else if (func_8012E040(500)) {
                        func_800FCEB4(0x27);
                    } else {
                        func_800FCEB4(0x29);
                    }
                    break;
                }
            } else if (D_80159618->unk80 & 0x40) {
                if (place == 4) {
                    func_800FCEB4(0x28);
                    return 1;
                }
                if (D_8015A6F0->unk68 > 170.0) {
                    if (!(func_8012EA74(&D_80159674, &D_8016B720->unk120) < 130.0) ||
                        func_8012E0DC(func_8012E294(func_8012EA9C(&D_80159674, &D_8016B720->unk120), D_8015A6F0->unk64)) >= 0x200) {
                        func_800FCEB4(0x44);
                    } else {
                        func_800FCEB4(6);
                    }
                } else {
                    func_800FCEB4(6);
                }
            } else {
                func_800F559C();
            }
            return 1;
        }
        break;
    case 1:
        if (D_8016B92C->unkAA >= 0x40 && D_8016B71C->unkAA >= 0x40) {
            return 0;
        }
        if ((D_8015A6F0->unk80 & 0x20) && !func_80138B14(D_8016B8E8->unk9E) && func_800F5D9C()) {
            if ((D_8016B8E8->unk82 & 2) && (((D_8016B8E8->unk9E & 2) && !(D_8016B8E8->unk60 & 2)) ||
                                            (!(D_8016B8E8->unk9E & 2) && (D_8016B8E8->unk60 & 2)))) {
                man = D_80159618;
                if (man->unkE9 & 0x10) {
                    man = D_8016B720;
                }
                if ((man->unk82 & 2) &&
                    (((man->unk9E & 2) && !(man->unk60 & 2)) || (!(man->unk9E & 2) && (man->unk60 & 2)))) {
                    func_800FCEB4(0x76);
                    return 1;
                }
            }
        }
        if (D_8016B8E8->unk96 & 0xC0) {
            if (!(D_8015A6F0->unk80 & 0x20) || func_80138B14(D_8016B8E8->unk9E)) {
                if (D_8016B8E8->unk96 & 0x40) {
                    if (!(D_80159618->unk80 & 0xC0)) {
                        if (D_8015A6F0->unk82 & 1) {
                            if (D_8015A6F0->unk68 > 170.0) {
                                func_800F2968(1);
                            } else {
                                func_800FCEB4(func_8012E040(500) ? 6 : 1);
                            }
                            return 1;
                        }
                    } else if (D_8016B8E8->unk82 & D_8016B720->unk82 & 1) {
                        func_800F559C();
                        return 1;
                    }
                }
                if (!(D_80159618->unk80 & 0xC0)) {
                    func_800F559C();
                    return 1;
                }
                if (D_8016B92C->unk82 & 1) {
                    if (D_8016B8E8->unk82 & 4) {
                        func_800FCEB4(0x22);
                    } else {
                        func_800FCEB4(0x21);
                    }
                    return 1;
                }
                if ((D_800A9950 & 0x4000) && (D_8016B92C->unk82 & 4)) {
                    if (D_8016B8E8->unk82 & 1) {
                        func_800FCEB4(0x24);
                    } else if (D_8016B8E8->unk82 & 2) {
                        if ((side ^ 2) == D_8016B8E8->unk60) {
                            func_800FCEB4(0x21);
                        } else {
                            func_800FCEB4(0x23);
                        }
                    } else {
                        func_800FCEB4(0x22);
                    }
                    return 1;
                }
            }
        }
        break;
    }
    return 0;
}
