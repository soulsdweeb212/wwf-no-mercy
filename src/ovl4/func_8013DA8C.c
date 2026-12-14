#include "common.h"

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;
typedef struct Wall {
    char pad0[0x24];
    s16 unk24;                          /* number */
    u16 unk26;
    u16 unk28;
} Wall;
typedef struct Man {
    char pad0[0x14];
    s32 unk14;
    char pad18[0x48];
    s32 unk60;
    char pad64[0x1E];
    u16 unk82;
    u16 unk84;
    char pad86[0x46];
    s16 unkCC;
    char padCE[0x12];
    s16 unkE0;
    char padE2[0x1A];
    Vec3 unkFC;
    char pad108[0x240];
    SLOT_OF(Wall) unk348;
    char pad34C[0xC];
} Man;                                  /* 0x358 */
typedef struct Task {
    s32 unk0;
    char pad4[0x1C];
    u16 unk20;
    u16 unk22;
    char pad24[0x8];
    SLOT_OF(Man) unk2C;
} Task;
extern s32 D_80097EC0;
extern u16 D_8014D218[4];
extern u16 D_8014DF60[2][3];
extern u8 D_8016B928;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 */
void func_800EB6D4(Man *, s32);
#endif
s32 func_800EDC84(s32);
s32 func_80120398(Man *);
s32 func_801203D0(Man *);
s32 func_80132EEC(s32);
s32 func_801380F8(Man *);
s32 func_801382BC(Task *);
void func_80138D40(Man *);

/* the direction pushed; the cast keeps the 0xF00 from being folded into the wall's flags */
#define PUSHED(task) ((s16) ((task)->unk20 & 0xF00))

/* button handler at a wall or the ring edge: starts climbing (6E) or jumping (6F) over it */
s32 func_8013DA8C(Task *arg0) {
    Man *man = SLOT_PTR(Man, arg0->unk2C);
    u16 dir;
    s32 i;

    if (arg0->unk22 & 8) {
        if ((SLOT_PTR(Wall, man->unk348)->unk26 & 2) && (SLOT_PTR(Wall, man->unk348)->unk28 & 4) &&
            (dir = SLOT_PTR(Wall, man->unk348)->unk26 & PUSHED(arg0)) != 0) {
            man->unkCC = func_80132EEC(dir);
            if (func_801382BC(arg0)) {
                return 1;
            }
            func_800EB6D4(man, 0x6E);
            return 1;
        }
        if ((SLOT_PTR(Wall, man->unk348)->unk26 & 4) && (SLOT_PTR(Wall, man->unk348)->unk26 & PUSHED(arg0))) {
            if (func_80120398(man) && (SLOT_PTR(Wall, man->unk348)->unk28 & 4)) {
                switch (man->unk60) {
                case 0:
                case 1:
                    if (func_800EDC84(0) && (D_8016B928 & 1) &&
                        ((man->unk60 == 0 && man->unkFC.x > 175.0) || (man->unk60 == 1 && man->unkFC.z > 175.0))) {
                        for (i = 0; i < 3; i++) {
                            if ((arg0->unk20 & 0xF00) == D_8014DF60[0][i]) {
                                func_800EB6D4(man, 0x6E);
                                man->unk84 |= 4;
                                return 1;
                            }
                        }
                    }
                    break;
                case 2:
                case 3:
                    if (func_800EDC84(1) && (D_8016B928 & 2) &&
                        ((man->unk60 == 2 && man->unkFC.x < -175.0) || (man->unk60 == 3 && man->unkFC.z < -175.0))) {
                        for (i = 0; i < 3; i++) {
                            if ((arg0->unk20 & 0xF00) == D_8014DF60[1][i]) {
                                func_800EB6D4(man, 0x6E);
                                man->unk84 |= 8;
                                return 1;
                            }
                        }
                    }
                    break;
                }
            }
            if (SLOT_PTR(Wall, man->unk348)->unk28 & 8) {
                if (D_80097EC0 & 0x2000) {
                    if (func_801382BC(arg0)) {
                        return 1;
                    }
                    if (!func_801203D0(man)) {
                        if (func_801380F8(man)) {
                            return 1;
                        }
                    } else {
                        func_80138D40(man);
                    }
                }
                if (func_801203D0(man)) {
                    func_800EB6D4(man, 0x6F);
                    return 1;
                }
            }
            if ((SLOT_PTR(Wall, man->unk348)->unk28 & 4) && func_80120398(man)) {
                if (arg0->unk20 & D_8014D218[man->unk60]) {
                    man->unkCC = man->unk60;
                    func_800EB6D4(man, 0x6E);
                    return 1;
                }
            }
        }
        if ((SLOT_PTR(Wall, man->unk348)->unk26 & 0x10) && (SLOT_PTR(Wall, man->unk348)->unk28 & 8) &&
            (SLOT_PTR(Wall, man->unk348)->unk26 & PUSHED(arg0))) {
            if (func_801203D0(man)) {
                func_800EB6D4(man, 0x6F);
                return 1;
            }
        }
        if ((SLOT_PTR(Wall, man->unk348)->unk26 & 8) && (SLOT_PTR(Wall, man->unk348)->unk26 & PUSHED(arg0)) &&
            (SLOT_PTR(Wall, man->unk348)->unk28 & 8)) {
            if (SLOT_PTR(Wall, man->unk348)->unk24 >= 0x2D) {
                if (SLOT_PTR(Wall, man->unk348)->unk24 == 0x2F && (D_8016B928 & 1) && func_800EDC84(0)) {
                    func_800EB6D4(man, 0x6F);
                    man->unk84 |= 4;
                    return 1;
                }
                if (SLOT_PTR(Wall, man->unk348)->unk24 == 0x34 && (D_8016B928 & 2) && func_800EDC84(1)) {
                    func_800EB6D4(man, 0x6F);
                    man->unk84 |= 8;
                    return 1;
                }
            } else {
                func_800EB6D4(man, 0x6F);
                man->unk84 |= 1;
                return 1;
            }
        }
        if ((SLOT_PTR(Wall, man->unk348)->unk26 & 0x10E0) && (SLOT_PTR(Wall, man->unk348)->unk26 & PUSHED(arg0)) &&
            (SLOT_PTR(Wall, man->unk348)->unk28 & 4)) {
            func_800EB6D4(man, 0x6E);
            return 1;
        }
        if ((SLOT_PTR(Wall, man->unk348)->unk26 & 0x2000) && (SLOT_PTR(Wall, man->unk348)->unk26 & PUSHED(arg0)) &&
            (SLOT_PTR(Wall, man->unk348)->unk28 & 8)) {
            if (SLOT_PTR(Wall, man->unk348)->unk24 == 0xA6) {
                func_800EB6D4(man, 0x6F);
                man->unk84 |= 2;
                return 1;
            }
            if (SLOT_PTR(Wall, man->unk348)->unk24 >= 0x9C && SLOT_PTR(Wall, man->unk348)->unk24 <= 0x9F) {
                func_800EB6D4(man, 0x6F);
                man->unk84 |= 0x10;
                return 1;
            }
            if (SLOT_PTR(Wall, man->unk348)->unk24 >= 0xC4 && SLOT_PTR(Wall, man->unk348)->unk24 <= 0xC7) {
                func_800EB6D4(man, 0x6F);
                man->unk84 |= 0x20;
                return 1;
            }
        }
    }
    if (man->unk82 & 0x400) {
        if ((SLOT_PTR(Wall, man->unk348)->unk26 & arg0->unk20 & 0x800) && (SLOT_PTR(Wall, man->unk348)->unk28 & 8)) {
            man->unkE0++;
            if ((arg0->unk22 & 8) || man->unkE0 > 0x14) {
                func_800EB6D4(man, 0xC4);
                return 1;
            }
        }
        if ((SLOT_PTR(Wall, man->unk348)->unk26 & arg0->unk20 & 0x400) && (SLOT_PTR(Wall, man->unk348)->unk28 & 4)) {
            man->unkE0++;
            if ((arg0->unk22 & 8) || man->unkE0 > 0x14) {
                func_800EB6D4(man, 0x6F);
                return 1;
            }
        }
    }
    return 0;
}
