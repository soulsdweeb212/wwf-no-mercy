#include "common.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct {
    Vec3 d;                              /* b - a */
    Vec3 len;                            /* lengths in the planes yz, xz, xy */
    Vec3 ang;                            /* angles in the planes zy, xz, xy */
} Delta;                                 /* 0x24 */
typedef struct Move {
    char pad0[2];
    s16 unk2;
    char pad4[0xC];
    s8 unk10;
    char pad11[0xF];
    s32 unk20;
} Move;
typedef struct Looks {
    char pad0[0x14];
    s8 unk14;
} Looks;
typedef struct Man {
    char pad0[0x14];
    s32 unk14;
    char pad18[0x8];
    s32 unk20;
    char pad24[0x8];
    s32 unk2C;
    char pad30[0x30];
    s32 unk60;
    char pad64[0x1E];
    u16 unk82;
    char pad84[0x6];
    u16 unk8A;
    char pad8C[0x40];
    s16 unkCC;
    char padCE[0x2];
    s16 unkD0;
    s16 unkD2;
    char padD4[0x16];
    u8 unkEA;
    char padEB[0x11];
    Vec3 unkFC;
    char pad108[0x4];
    s32 unk10C;
    char pad110[0x4];
    Vec3 unk114[20];
    char pad204[0x84];
    Vec3 unk288;
    char pad294[0xC];
    Vec3 unk2A0;
    char pad2AC[0x38];
    SLOT_OF(Looks) unk2E4;
    char pad2E8[0x12];
    u8 unk2FA;
    u8 unk2FB;
    char pad2FC[0xC];
    s16 unk308;
    char pad30A[0x6];
    SLOT_OF(Move) unk310;
    char pad314[0x44];
} Man;                                  /* 0x358 */
extern s32 D_8014D1E8[4];
extern s32 D_8014D1F8[4];
extern s32 D_8014D208[4];
extern f32 D_8014DCC0[5];

s32 func_8012E0DC(s32);
f32 func_8012E0F0(f32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E13C */
s32 func_8012E13C(s32, s32);
#endif
s32 func_8012E294(s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EA9C and func_8012EAC4 */
s32 func_8012EA9C(Vec3 *, Vec3 *);
void func_8012EAC4(s32, f32, Vec3 *);
#endif
void func_8012EB34(Vec3 *, Vec3 *, Delta *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EE14 */
Vec3 *func_8012EE14(Vec3 *, Vec3 *, Vec3 *);
#endif
void func_8012EE4C(Vec3 *, f32, Vec3 *);
s32 func_80139D80(Man *, Man *);

/* sets the target and the speed of a dive */
void func_80138F54(Man *man, Man *other) {
    Vec3 far;
    Vec3 dir;
    Vec3 step;
    Delta delta;
    s32 angle;
    s32 diff;
    s32 side;
    f32 limit;
    f32 reach;

    man->unkD0 = man->unk2FB - man->unk2FA + 1;
    if (man->unkD0 <= 0) {
        man->unkD0 = 1;
    }
    man->unkD2 = 6;
    man->unkEA &= 8;
    if (man->unk82 & 8) {
        man->unkEA |= 0xC0;
    } else {
        man->unkEA |= 0x40;
    }
    limit = 0.0f;
    switch (man->unk14) {
    case 0x79:
    case 0x7B:
    case 0x7C:
        man->unk82 &= ~4;
        man->unk82 |= 3;
        if (man->unkEA & 0x80) {
            man->unk288.y = (90.0 - (man->unkFC.y - 23.7)) / (f32) man->unkD0;
            limit = 120.0f;
        } else {
            man->unk288.y = 0.0f;
            limit = 60.0f;
        }
        break;
    case 0x7A:
    case 0x7D:
        man->unk82 &= ~1;
        man->unk82 |= 6;
        if (man->unkEA & 0x80) {
            man->unk288.y = (23.7 - man->unkFC.y) / (f32) man->unkD0;
            limit = 120.0f;
        } else {
            man->unk288.y = -90.0 / (f32) man->unkD0;
            limit = 60.0f;
        }
        break;
    case 0x72:
    case 0x75:
        man->unk82 &= 0xF800;
        man->unk82 |= 4;
        man->unkEA &= ~0x40;
        break;
    case 0x76:
        man->unk82 &= ~2;
        man->unk82 |= 4;
        limit = 100.0f;
        break;
    case 0x73:
    case 0x78:
        limit = 100.0f;
        break;
    case 0x74:
        limit = 60.0f;
        break;
    case 0x77:
        man->unk82 &= 0xF800;
        man->unk82 |= 1;
        limit = 100.0f;
        break;
    case 0xC0:
        man->unk82 = 4;
        limit = 60.0f;
        break;
    }
    func_8012EB34(&man->unk114[1], &other->unk114[SLOT_PTR(Move, man->unk310)->unk10], &delta);
    switch (man->unk308) {
    case 0x110:
        if (man->unk8A & 4) {
            side = (man->unk60 - 1) & 3;
        } else {
            side = man->unk60;
        }
        func_8012EAC4(D_8014D1F8[side], 480.83261f, &far);
        angle = func_8012EA9C(&man->unk114[1], &far);
        diff = func_8012E294(angle, (s32) delta.ang.y);
        if (man->unk8A & 4) {
            if (diff > 0) {
                delta.ang.y = angle;
            } else if (diff < -0x200) {
                delta.ang.y = func_8012E13C(angle, 0x200);
            }
        } else {
            if (diff < 0) {
                delta.ang.y = angle;
            } else if (diff > 0x200) {
                delta.ang.y = func_8012E13C(angle, -0x200);
            }
        }
        man->unk2C = delta.ang.y;
        break;
    case 0x10D:
    case 0x116:
        angle = D_8014D1E8[man->unkCC];
        diff = func_8012E294(angle, (s32) delta.ang.y);
        if (func_8012E0DC(diff) >= 0xE4) {
            if (diff < 0) {
                diff = 0xE3;
            } else {
                diff = -0xE3;
            }
            delta.ang.y = func_8012E13C(angle, diff);
        }
        man->unk2C = func_8012E13C((s32) delta.ang.y, 0x800);
        break;
    case 0x10E:
        angle = D_8014D208[man->unkCC];
        diff = func_8012E294(angle, (s32) delta.ang.y);
        if (func_8012E0DC(diff) >= 0xE4) {
            if (diff < 0) {
                diff = 0xE3;
            } else {
                diff = -0xE3;
            }
            delta.ang.y = func_8012E13C(angle, diff);
        }
        man->unk2C = func_8012E13C((s32) delta.ang.y, 0x800);
        break;
    case 0x111:
    case 0x112:
    case 0x113:
    case 0x119:
        angle = man->unk10C;
        diff = func_8012E294(angle, (s32) delta.ang.y);
        if (func_8012E0DC(diff) >= 0x156) {
            if (diff < 0) {
                diff = 0x155;
            } else {
                diff = -0x155;
            }
            delta.ang.y = func_8012E13C(angle, diff);
        }
        man->unk2C = delta.ang.y;
        break;
    case 0x105:
    case 0x106:
        man->unkEA |= 2;
    case 0x100:
    case 0x101:
    case 0x117:
        if (!(man->unkEA & 0x80)) {
            angle = D_8014D208[man->unkCC];
            diff = func_8012E294(angle, (s32) delta.ang.y);
            if (func_8012E0DC(diff) >= 0x1C8) {
                if (diff < 0) {
                    diff = 0x1C7;
                } else {
                    diff = -0x1C7;
                }
                delta.ang.y = func_8012E13C(angle, diff);
            }
        }
        man->unk2C = delta.ang.y;
        if (SLOT_PTR(Move, man->unk310)->unk20 & 8) {
            man->unk2C = func_8012E13C(man->unk2C, 0x800);
        }
        break;
    case 0x108:
        man->unkEA |= 2;
    case 0x107:
    case 0x118:
        if (!(man->unkEA & 0x80)) {
            angle = D_8014D1F8[man->unkCC];
            diff = func_8012E294(angle, (s32) delta.ang.y);
            if (func_8012E0DC(diff) >= 0x4E4) {
                if (diff < 0) {
                    diff = 0x4E3;
                } else {
                    diff = -0x4E3;
                }
                delta.ang.y = func_8012E13C(angle, diff);
            }
        }
        man->unk2C = delta.ang.y;
        if (SLOT_PTR(Move, man->unk310)->unk20 & 8) {
            man->unk2C = func_8012E13C(man->unk2C, 0x800);
        }
        break;
    case 0x4B:
        man->unk2C = delta.ang.y;
        break;
    }
    reach = SLOT_PTR(Move, man->unk310)->unk2 * 2.0 * D_8014DCC0[SLOT_PTR(Looks, man->unk2E4)->unk14];
    if (reach <= delta.len.y) {
        delta.len.y = reach;
        man->unkEA |= 1;
    }
    if (delta.len.y <= limit) {
        delta.len.y = limit;
    }
    func_8012EAC4((s32) delta.ang.y, 1.0f, &dir);
    func_8012EE4C(&dir, delta.len.y, &step);
    func_8012EE14(&man->unk114[1], &step, &man->unk2A0);
    if (man->unkEA & 0x80) {
        switch (man->unk14) {
        case 0x79:
        case 0x7B:
        case 0x7C:
            if (!func_80139D80(man, other)) {
                if (func_8012E0F0(man->unk2A0.x) > 280.0 || func_8012E0F0(man->unk2A0.z) > 280.0) {
                    man->unk82 = 6;
                    man->unk288.y = (23.7 - man->unkFC.y) / (f32) man->unkD0;
                } else if (func_8012E0F0(man->unk2A0.x) > 230.0 || func_8012E0F0(man->unk2A0.z) > 230.0) {
                    func_8012EE4C(&dir, -50.0f, &step);
                    func_8012EE14(&man->unk2A0, &step, &man->unk2A0);
                    if (func_8012E0F0(man->unkFC.x) > 280.0 || func_8012E0F0(man->unkFC.z) > 280.0) {
                        man->unk82 = 6;
                        man->unk288.y = (23.7 - man->unkFC.y) / (f32) man->unkD0;
                    }
                }
            }
            break;
        case 0x7A:
        case 0x7D:
            if (!func_80139D80(man, other)) {
                if (func_8012E0F0(man->unk2A0.x) < 230.0 && func_8012E0F0(man->unk2A0.z) < 230.0) {
                    man->unk82 = 1;
                    man->unk288.y = (90.0 - (man->unkFC.y - 23.7)) / (f32) man->unkD0;
                } else if (func_8012E0F0(man->unk2A0.x) < 280.0 && func_8012E0F0(man->unk2A0.z) < 280.0) {
                    func_8012EE4C(&dir, -50.0f, &step);
                    func_8012EE14(&man->unk2A0, &step, &man->unk2A0);
                    if (func_8012E0F0(man->unkFC.x) < 280.0 && func_8012E0F0(man->unkFC.z) < 280.0) {
                        man->unk82 = 1;
                        man->unk288.y = (90.0 - (man->unkFC.y - 23.7)) / (f32) man->unkD0;
                    }
                }
            }
            break;
        }
    }
}
