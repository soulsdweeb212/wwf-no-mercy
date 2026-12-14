#include "common.h"

typedef struct { f32 x, y, z; } Vec3;

typedef struct Wall {
    u8 pad0[0x18];
    Vec3 unk18;
    u8 pad24[4];
    u16 unk28;
} Wall;

typedef struct Man { /* 0x358 bytes, D_80159990[] */
    u8 pad0[0x18];
    s32 unk18;
    u8 pad1C[0x54];
    u32 unk70;
    u32 unk74;
    u8 pad78[0xA];
    u16 unk82;
    u16 unk84;
    u16 unk86;
    u8 pad88[2];
    u16 unk8A;
    u8 pad8C[0x12];
    s16 unk9E;
    u8 padA0[4];
    s16 unkA4;
    u8 padA6[0x26];
    s16 unkCC;
    u8 padCE[0x3E];
    s32 unk10C;
    u8 pad110[0x10];
    Vec3 unk120;
    u8 pad12C[0x21C];
    SLOT_OF(Wall) unk348;
} Man;

typedef struct Task {
    u8 pad0[0x20];
    u16 unk20;
    u16 unk22;
    u8 pad24[8];
    SLOT_OF(Man) unk2C;
    SLOT_OF(Man) unk30;
    SLOT_OF(Man) unk34;
    SLOT_OF(Man) unk38;
} Task;

extern s32 D_80097EC0;
extern s32 D_8014D208[];

void func_80017780(s16, s16);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 */
void func_800EB6D4(Man *, s32);
#endif
s16 func_800EE4D4(Wall *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80112074 */
void func_80112074(Man *, Man *);
#endif
s32 func_801202F4(Man *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012BE50, func_8012C00C and func_8012C928 */
s32 func_8012BE50(Vec3 *, s32);
void func_8012C00C(Man *, f32);
u16 func_8012C928(Man *, f32, s32, s32);
#endif
s32 func_8012E040(s32);
s32 func_8012E0DC(s32);
f32 func_8012E0F0(f32);
s32 func_8012E294(s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EAC4 */
void func_8012EAC4(s32, f32, Vec3 *);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EF14 */
f32 func_8012EF14(Vec3 *, Vec3 *);
#endif
void func_8012F660(Task *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(Man *, s32, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80132FFC */
void func_80132FFC(Man *, u16, u16, s32);
#endif
s32 func_8013F820(Man *);

void func_800E873C(Task *arg0) {
    Man *man = SLOT_PTR(Man, arg0->unk2C);
    Vec3 dir;
    f32 dot;
    s32 anim;
    s32 angle;

    switch (man->unk18) {
    case 0:
        if (!(man->unk74 & 0x80000)) {
            func_80112074(SLOT_PTR(Man, arg0->unk38), man);
        }
        if (man->unk74 & 0x20) {
            anim = 0x2F1C;
        } else if (man->unk74 & 0x8000000) {
            anim = 0x3243;
            func_80017780(man->unk9E, func_800EE4D4(SLOT_PTR(Wall, man->unk348)));
        } else if (man->unk74 & 0x1300000) {
            anim = 0x30FD;
        } else if (man->unk74 & 0x400000) {
            anim = 0x30FF;
        } else {
            anim = 0x3101;
        }
        func_8012F848(man, anim + ((man->unk74 >> 25) & 1), 3);
        man->unk18++;
        break;
    case 1:
        func_80132FFC(man, arg0->unk20, arg0->unk22, 1);
        func_8012C00C(man, 4.0f);
        if (!(man->unk70 & 0x20000) && func_8012C928(man, 2.0f, 0, 0x4082)) {
            func_8012EAC4(man->unk10C, 1.0f, &dir);
            dot = func_8012EF14(&SLOT_PTR(Wall, man->unk348)->unk18, &dir);
            if ((man->unk82 & 1) && man->unkA4 < 0xB) {
                if (man->unkA4 >= 5 && func_8012E040(0x320) && dot > 0.93969262) {
                    func_800EB6D4(man, 0x17);
                    break;
                }
                if (!(D_80097EC0 & 0x10000) && func_801202F4(man)) {
                    func_800EB6D4(man, 0x70);
                    break;
                }
                man->unkCC = func_8012BE50(&man->unk120, 0);
                if (man->unkCC != -1 && func_8013F820(man)) {
                    angle = func_8012E0DC(func_8012E294(D_8014D208[man->unkCC], man->unk10C));
                    if (angle < 0x300 || angle > 0x500) {
                        if (angle < 0x300) {
                            man->unk8A &= ~1;
                        } else {
                            man->unk8A |= 1;
                        }
                        man->unk86 = 0;
                        func_800EB6D4(man, 0x18);
                        break;
                    }
                }
            }
            if ((SLOT_PTR(Wall, man->unk348)->unk28 & 0x400) && func_8012E0F0(dot) > 0.707106781) {
                func_800EB6D4(man, 0xC1);
                if (dot < 0.0) {
                    man->unk84 |= 1;
                }
                break;
            }
        }
        func_8012F660(arg0, 0x200);
        break;
    }
}
