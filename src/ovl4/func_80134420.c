#include "common.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct Move {
    char pad0[0x17];
    s8 unk17;
    char pad18[8];
    s32 unk20;
} Move;
typedef struct Man {
    char pad0[0x14];
    s32 unk14;
    s32 unk18;
    char pad1C[0x4];
    s32 unk20;
    char pad24[0x3C];
    s32 unk60;
    char pad64[0x10];
    u32 unk74;
    s32 unk78;
    char pad7C[0x6];
    u16 unk82;
    u16 unk84;
    char pad86[0x4];
    u16 unk8A;
    char pad8C[0x10];
    u16 unk9C;
    char pad9E[0x14];
    s16 unkB2;
    char padB4[0x18];
    s16 unkCC;
    char padCE[0x2E];
    Vec3 unkFC;
    char pad108[0x4];
    s32 unk10C;
    char pad110[0x4];
    Vec3 unk114[20];
    char pad204[0x94];
    s32 unk298;
    char pad29C[0x50];
    u8 unk2EC;
    char pad2ED[0x1B];
    s16 unk308;
    char pad30A[0x6];
    SLOT_OF(Move) unk310;
    char pad314[0x44];
} Man;                                  /* 0x358 */
extern Vec3 D_8014D1A8[4];
extern s32 D_8014D1D8[4];
extern s32 D_8014D1E8[4];
extern s32 D_8014D1F8[4];
extern s32 D_8014D208[4];

void func_800EBB28(Man *, Vec3 *, Vec3 *, s32);
void func_800EBBB4(Man *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E13C */
s32 func_8012E13C(s32, s32);
#endif
s32 func_8012E294(s32, s32);
void func_8012E374(Vec3 *, Vec3 *, s32, Vec3 *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EA9C */
s32 func_8012EA9C(Vec3 *, Vec3 *);
#endif
void func_801351E4(Man *, s32, s32, f32);
void func_8013533C(Man *, Man *);

/* where a state starts: the position and the angle the man is moved to, in how many frames */
#ifdef TARGET_PC
void func_80134420(void *arg0, void *arg1, s32 dirs) {
    /* PC: port_decls.h declares the records void *, because each caller has types of its own for them. */
    Man *man = arg0;
    Man *other = arg1;
#else
void func_80134420(Man *man, Man *other, s32 dirs) {
#endif
    Vec3 base;
    Vec3 off;
    Vec3 pos;
    s32 angle;
    s32 frames;
    s32 ang2;
    s32 mode;
    f32 dist;

    base.x = 0.0f;
    base.y = 0.0f;
    base.z = 0.0f;
    off.x = 0.0f;
    off.y = 0.0f;
    off.z = 0.0f;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    mode = 1;
    switch (man->unk14) {
    case 0xA:
        off.z = 73.539108f;
        base = D_8014D1A8[man->unkCC];
        frames = 8;
        angle = D_8014D1F8[man->unkCC];
        ang2 = D_8014D208[man->unkCC];
        break;
    case 0x88:
        off.z = 91.923881f;
        base = D_8014D1A8[man->unkCC];
        frames = 10;
        angle = D_8014D1F8[man->unkCC];
        ang2 = D_8014D208[man->unkCC];
        break;
    case 0x89:
        mode = 0;
        frames = 6;
        if (other->unk78 & 0x80) {
            angle = D_8014D1F8[man->unkCC];
            switch (man->unkCC) {
            case 0:
                pos.x = 229.15f;
                pos.z = 229.15f;
                break;
            case 1:
                pos.x = 229.15f;
                pos.z = -229.15f;
                break;
            case 2:
                pos.x = -229.15f;
                pos.z = -229.15f;
                break;
            case 3:
                pos.x = -229.15f;
                pos.z = 229.15f;
                break;
            }
        } else {
            angle = D_8014D208[man->unkCC];
            switch (man->unkCC) {
            case 0:
                pos.x = 230.85f;
                pos.z = 230.85f;
                break;
            case 1:
                pos.x = 230.85f;
                pos.z = -230.85f;
                break;
            case 2:
                pos.x = -230.85f;
                pos.z = -230.85f;
                break;
            case 3:
                pos.x = -230.85f;
                pos.z = 230.85f;
                break;
            }
        }
        break;
    case 0x5C:
        off.x = 0.0f;
        off.z = 80.0f;
        base = other->unk114[1];
        frames = 6;
        angle = func_8012E13C(other->unk10C, 0x800);
        ang2 = other->unk10C;
        break;
    case 0x8A:
        mode = 2;
        func_801351E4(man, 8, 0x800, 55.0f);
        break;
    case 0x65:
        off.x = 0.0f;
        off.z = 100.0f;
        base.x = other->unkFC.x;
        base.z = other->unkFC.z;
        frames = 6;
        angle = func_8012E13C(other->unk10C, 0x800);
        ang2 = other->unk10C;
        break;
    case 0x72:
        mode = 2;
        func_801351E4(man, 7, 0x800, 47.0f);
        break;
    case 0x73:
        mode = 2;
        func_801351E4(man, 7, 0x800, 50.0f);
        break;
    case 0x74:
        off.z = 73.539108f;
        base = D_8014D1A8[man->unkCC];
        frames = 7;
        angle = D_8014D1F8[man->unkCC];
        ang2 = D_8014D208[man->unkCC];
        break;
    case 0x70:
        mode = 2;
        angle = (man->unk74 & 0x2000000) ? 0x800 : 0;
        func_801351E4(man, 6, angle, 55.0f);
        break;
    case 0x6E:
        mode = 2;
        if (man->unk82 & 0x3E0) {
            dist = 30.0f;
        } else if (man->unk82 & 0x400) {
            func_8013533C(man, other);
            break;
        } else {
            dist = 55.0f;
        }
        func_801351E4(man, 6, 0x800, dist);
        break;
    case 0x6F:
        if (man->unk84 & 0xC) {
            mode = 0;
            frames = 6;
            if (man->unk84 & 4) {
                angle = -0x600;
                pos.x = 370.74875f;
                pos.z = 370.74875f;
            } else {
                angle = 0x200;
                pos.x = -370.74875f;
                pos.z = -370.74875f;
            }
        } else {
            mode = 2;
            dist = 55.0f;
            if (man->unk84 & 0x33) {
                dist = 65.0f;
            }
            func_801351E4(man, 6, 0x800, dist);
        }
        break;
    case 0x11:
    case 0x13:
        frames = man->unk2EC;
        angle = man->unk10C;
        pos.x = man->unk114[1].x;
        pos.z = man->unk114[1].z;
        mode = 0;
        switch (man->unkCC) {
        case 0:
        case 2:
            if ((dirs & 0x200) && man->unk114[1].x < -125.0) {
                pos.x = -125.0f;
            }
            if ((dirs & 0x100) && man->unk114[1].x > 125.0) {
                pos.x = 125.0f;
            }
            break;
        case 1:
        case 3:
            if ((dirs & 0x400) && man->unk114[1].z < -125.0) {
                pos.z = -125.0f;
            }
            if ((dirs & 0x800) && man->unk114[1].z > 125.0) {
                pos.z = 125.0f;
            }
            break;
        }
        break;
    case 0x94:
        if (man->unk18 < 2) {
            off.z = 80.0f;
            base = other->unk114[1];
            angle = D_8014D1D8[other->unk60];
            ang2 = D_8014D1E8[other->unk60];
        } else {
            off.z = 80.0f;
            base = other->unk114[1];
            angle = D_8014D1F8[other->unkCC];
            ang2 = D_8014D208[other->unkCC];
        }
        frames = 12;
        break;
    case 0x66:
        off.x = 0.0f;
        off.z = 100.0f;
        base.x = other->unk114[1].x;
        base.z = other->unk114[1].z;
        frames = 6;
        angle = func_8012E13C(other->unk10C, 0x800);
        ang2 = other->unk10C;
        break;
    case 0x7F:
        if (man->unk84 & 0x10) {
            angle = D_8014D1E8[man->unk60];
            pos.x = man->unk114[1].x;
            pos.z = 266.5f;
            mode = 0;
            frames = 6;
        } else if (man->unk84 & 8) {
            angle = D_8014D1D8[other->unk60];
            pos.x = other->unk114[1].x;
            pos.z = 193.5f;
            mode = 0;
            frames = 6;
        } else {
            off.x = 0.0f;
            off.z = 53.5f;
            base.x = other->unk114[1].x;
            base.z = other->unk114[1].z;
            angle = other->unk10C;
            frames = 6;
            ang2 = func_8012E13C(angle, 0x800);
        }
        break;
    case 0x80:
        if (other->unk84 & 0x10) {
            angle = D_8014D1E8[other->unk60];
            pos.x = other->unkFC.x;
            pos.z = 193.5f;
            mode = 0;
            frames = 6;
        } else if (other->unk84 & 8) {
            angle = D_8014D1D8[man->unk60];
            pos.x = man->unk114[1].x;
            pos.z = 266.5f;
            mode = 0;
            frames = 6;
        } else {
            off.x = 0.0f;
            off.z = 73.0f;
            base.x = other->unkFC.x;
            base.z = other->unkFC.z;
            angle = other->unk10C;
            frames = 6;
            ang2 = angle;
        }
        break;
    case 0x9B:
        mode = 2;
        func_801351E4(man, 3, 0x800, 55.0f);
        break;
    case 0x9A:
        mode = 2;
        func_801351E4(man, 3, 0x800, 80.0f);
        break;
    case 0x1C:
        off.x = 0.0f;
        off.z = 73.539108f;
        base.x = D_8014D1A8[man->unkCC].x;
        base.z = D_8014D1A8[man->unkCC].z;
        ang2 = D_8014D208[man->unkCC];
        frames = 8;
        if (SLOT_PTR(Move, man->unk310)->unk20 & 0x18) {
            angle = ang2;
        } else {
            angle = D_8014D1F8[man->unkCC];
        }
        break;
    case 0x3A:
        off.x = 0.0f;
        off.z = 40.0f;
        base.x = other->unkFC.x;
        base.z = other->unkFC.z;
        frames = 12;
        if (other->unk8A & 1) {
            ang2 = func_8012E13C(other->unk10C, 0x800);
            angle = other->unk10C;
        } else {
            ang2 = other->unk10C;
            angle = func_8012E13C(ang2, 0x800);
        }
        break;
    case 0x3C:
        off.x = 0.0f;
        off.z = 40.0f;
        base.x = other->unkFC.x;
        base.z = other->unkFC.z;
        frames = 12;
        if (other->unk8A & 1) {
            ang2 = func_8012E13C(other->unk10C, 0x800);
            angle = other->unk10C;
        } else {
            ang2 = other->unk10C;
            angle = func_8012E13C(ang2, 0x800);
        }
        break;
    case 0x40:
        off.x = 0.0f;
        off.z = 40.0f;
        base.x = other->unkFC.x;
        base.z = other->unkFC.z;
        ang2 = other->unk10C;
        angle = func_8012E13C(ang2, 0x800);
        frames = 12;
        break;
    case 0x69:
        pos.x = man->unk114[1].x;
        pos.z = man->unk114[1].z;
        mode = 0;
        frames = 6;
        angle = func_8012EA9C(&man->unk114[1], &other->unk114[1]);
        break;
    case 0x6A:
        off.x = 0.0f;
        off.z = 100.0f;
        base.x = other->unkFC.x;
        base.z = other->unkFC.z;
        ang2 = func_8012EA9C(&other->unkFC, &man->unk114[1]);
        angle = func_8012E13C(ang2, 0x800);
        frames = 6;
        break;
    case 0xA1:
        if (other->unk308 == 0x68) {
            switch (SLOT_PTR(Move, other->unk310)->unk17) {
            case 0:
                off.x = 0.0f;
                off.z = 100.0f;
                break;
            case 1:
                off.x = 33.0f;
                off.z = 52.0f;
                break;
            case 2:
                off.x = -33.0f;
                off.z = 52.0f;
                break;
            }
        } else {
            switch (SLOT_PTR(Move, other->unk310)->unk17) {
            case 0:
                off.x = 0.0f;
                off.z = 70.0f;
                break;
            case 1:
                off.x = 33.0f;
                off.z = 52.0f;
                break;
            case 2:
                off.x = -33.0f;
                off.z = 52.0f;
                break;
            }
        }
        base.x = other->unkFC.x;
        base.z = other->unkFC.z;
        frames = 6;
        angle = func_8012E13C(other->unk10C, (other->unk78 & 0x80) ? 0 : 0x800);
        ang2 = other->unk10C;
        break;
    case 0x8E:
        mode = 2;
        func_801351E4(man, 6, 0x800, 55.0f);
        break;
    case 0x91:
        mode = 2;
        func_801351E4(man, 6, 0x800, 55.0f);
        break;
    case 0xD:
    case 0xF:
        mode = 2;
        func_801351E4(man, 15, 0, 40.0f);
        break;
    case 0xB:
        if (other->unk9C & 4) {
            off.z = 56.568542f;
            base = D_8014D1A8[man->unkCC];
            angle = D_8014D208[man->unkCC];
            frames = 15;
            ang2 = angle;
        } else {
            mode = 2;
            dist = 40.0f;
            if (other->unk9C & 0x10) {
                dist = 50.0f;
            }
            func_801351E4(man, 15, 0, dist);
        }
        break;
    case 0xD0:
        mode = 2;
        func_801351E4(man, 15, 0, 50.0f);
        break;
    case 0x17:
        mode = 2;
        func_801351E4(man, 7, 0, 30.0f);
        break;
    case 0xC8:
        mode = 2;
        func_801351E4(man, 8, 0x800, 60.0f);
        break;
    case 0xCD:
        off.z = 50.0f;
        base = other->unk114[1];
        angle = other->unk10C;
        frames = 12;
        ang2 = func_8012E13C(angle, 0x800);
        break;
    }
    switch (mode) {
    case 0:
        func_800EBBB4(man);
        pos.y = man->unkFC.y;
        func_800EBB28(man, &man->unkFC, &pos, frames);
        break;
    case 1:
        func_800EBBB4(man);
        func_8012E374(&base, &off, ang2, &pos);
        pos.y = man->unkFC.y;
        func_800EBB28(man, &man->unkFC, &pos, frames);
        break;
    default:
        return;
    }
    man->unk298 = func_8012E294(angle, man->unk10C) / frames;
    man->unkB2 = frames;
}
