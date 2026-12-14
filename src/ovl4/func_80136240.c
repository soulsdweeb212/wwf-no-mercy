#include "common.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct {
    Vec3 d;                              /* b - a */
    Vec3 len;                            /* lengths in the planes yz, xz, xy */
    Vec3 ang;                            /* angles in the planes zy, xz, xy */
} Delta;                                 /* 0x24 */
typedef struct Body {
    Vec3 unk0;                           /* half axes */
    Vec3 unkC;                           /* centre */
    s32 unk18;                           /* angle */
} Body;                                  /* 0x1C */
typedef struct Place {
    Vec3 offset;
    s32 unkC;
    s32 angle;
    s32 unk14;
} Place;                                 /* 0x18 */
typedef struct Man {
    s32 unk0;
    char pad4[0x8];
    s32 unkC;
    char pad10[0x4];
    s32 unk14;
    s32 unk18;
    char pad1C[0x4];
    s32 unk20;
    s32 unk24;
    char pad28[0x4];
    s32 unk2C;
    char pad30[0x50];
    u16 unk80;
    u16 unk82;
    char pad84[0x6];
    u16 unk8A;
    char pad8C[0xC];
    u16 unk98;
    char pad9A[0x2];
    u16 unk9C;
    char pad9E[0x4];
    s16 unkA2;
    char padA4[0x2];
    s16 unkA6;
    char padA8[0x43];
    u8 unkEB;
    char padEC[0x10];
    Vec3 unkFC;
    char pad108[0x4];
    s32 unk10C;
    char pad110[0x10];
    Vec3 unk120;
    char pad12C[0x138];
    Vec3 unk264;
    char pad270[0xE8];
} Man;                                  /* 0x358 */
typedef struct Task {
    s32 unk0;
    char pad4[0x1C];
    u16 unk20;
    char pad22[0x2];
    u16 unk24;
    char pad26[0x6];
    SLOT_OF(Man) unk2C;
    SLOT_OF(Man) unk30;
} Task;
extern s32 D_8014D238[];
extern Place D_80159460[];

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB7DC */
void func_800EB7DC(Man *, s32, Man *, s32);
#endif
void func_800EB948(Man *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EBA84 and func_800EE1E4 */
s32 func_800EBA84(Man *, s32, s32, s32);
void func_800EE1E4(Man *);
#endif
s32 func_8012C974(Man *, Man *, s32, f32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C9B0 */
void func_8012C9B0(Man *, Man *, s32, f32, s32, s32);
#endif
void func_8012CA34(Man *, Man *, f32, Vec3 *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012CA7C */
void func_8012CA7C(Man *, Man *, s32, s32);
#endif
s32 func_8012E0DC(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E13C */
s32 func_8012E13C(s32, s32);
#endif
s32 func_8012E294(s32, s32);
void func_8012E374(Vec3 *, Vec3 *, s32, Vec3 *);
void func_8012E578(Man *, Body *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EA9C and func_8012EAC4 */
s32 func_8012EA9C(Vec3 *, Vec3 *);
void func_8012EAC4(s32, f32, Vec3 *);
#endif
void func_8012EB34(Vec3 *, Vec3 *, Delta *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012ECA0 */
void func_8012ECA0(Vec3 *, Vec3 *, Vec3 *);
#endif
s32 func_8012F660(Task *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(Man *, s32, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F980 */
void func_8012F980(Man *, s32, s32);
#endif
s32 func_80130364(Task *, s32, s32);
s32 func_80130878(Man *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80131BD0, func_80132374 and func_80132F28 */
void func_80131BD0(Man *, Vec3 *);
s32 func_80132374(Task *, Vec3 *, s32);
s32 func_80132F28(u16);
#endif
s32 func_80136D90(Man *, Man *);

/* state 46: the partner is in state 47 */
void func_80136240(Task *arg0) {
    Vec3 off;
    Vec3 pos;
    Vec3 move;
    Vec3 target;
    Body body;
    Delta delta;
    s32 angle;
    s32 n;
    s32 anim;
    s32 side;

    switch (SLOT_PTR(Man, arg0->unk2C)->unk18) {
    case 0:
        if (SLOT_PTR(Man, arg0->unk2C)->unk8A & 8) {
            func_8012F848(SLOT_PTR(void, arg0->unk2C), 0x2F8D, 3);
        } else {
            SLOT_PTR(Man, arg0->unk2C)->unk80 |= 1;
            SLOT_PTR(Man, arg0->unk2C)->unk8A |= 0x100;
            func_8012F848(SLOT_PTR(void, arg0->unk2C), func_80130364(arg0, 0, 0), 3);
        }
        SLOT_PTR(Man, arg0->unk2C)->unk18++;
        break;
    case 1:
        if (SLOT_PTR(Man, arg0->unk30)->unk8A & 1) {
            SLOT_PTR(Man, arg0->unk2C)->unkEB |= 2;
        }
        if (SLOT_PTR(Man, arg0->unk30)->unk80 & 0x10) {
            func_8012E578(SLOT_PTR(Man, arg0->unk30), &body);
            target.x = body.unkC.x;
            target.y = body.unkC.y;
            target.z = body.unkC.z;
        } else {
            target = SLOT_PTR(Man, arg0->unk30)->unk120;
        }
#ifdef TARGET_PC
        /* PC: the N64's statement; with the handle macros it needs more than one line. */
        angle = func_8012E0DC(func_8012E294(SLOT_PTR(Man, arg0->unk30)->unk10C,
                                            func_8012EA9C(&SLOT_PTR(Man, arg0->unk2C)->unk120, &target)));
#else
        angle = func_8012E0DC(func_8012E294(arg0->unk30->unk10C, func_8012EA9C(&arg0->unk2C->unk120, &target)));
#endif
        if (SLOT_PTR(Man, arg0->unk30)->unk8A & 1) {
            if (angle > 0x400) {
                SLOT_PTR(Man, arg0->unk2C)->unkEB |= 1;
            }
        } else if (angle < 0x400) {
            SLOT_PTR(Man, arg0->unk2C)->unkEB |= 1;
        }
        off.x = 0.0f;
        off.y = 0.0f;
        if (SLOT_PTR(Man, arg0->unk2C)->unkEB & 1) {
            if ((SLOT_PTR(Man, arg0->unk2C)->unkEB & 0x20) || !(SLOT_PTR(Man, arg0->unk30)->unk80 & 0x10)) {
                off.z = -130.0f;
            } else if (SLOT_PTR(Man, arg0->unk30)->unk8A & 1) {
                off.z = -130.0f;
            } else {
                off.z = -80.0f;
            }
        } else {
            if ((SLOT_PTR(Man, arg0->unk2C)->unkEB & 0x20) || !(SLOT_PTR(Man, arg0->unk30)->unk80 & 0x10)) {
                off.z = 150.0f;
            } else if (SLOT_PTR(Man, arg0->unk30)->unk8A & 1) {
                off.z = 110.0f;
            } else {
                off.z = 140.0f;
            }
        }
        if (SLOT_PTR(Man, arg0->unk30)->unk8A & 1) {
            off.z = -off.z;
        }
        func_8012E374(&SLOT_PTR(Man, arg0->unk30)->unkFC, &off, SLOT_PTR(Man, arg0->unk30)->unk10C, &pos);
        pos.y = SLOT_PTR(Man, arg0->unk2C)->unkFC.y;
        func_80132374(arg0, &pos, 0);
        SLOT_PTR(Man, arg0->unk2C)->unk18++;
    case 2:
        SLOT_PTR(Man, arg0->unk2C)->unk80 |= 1;
        if (!(SLOT_PTR(Man, arg0->unk2C)->unk8A & 8)) {
            SLOT_PTR(Man, arg0->unk2C)->unk8A |= 0x100;
        }
        func_8012CA34(SLOT_PTR(Man, arg0->unk2C), SLOT_PTR(Man, arg0->unk30), 4.0f, &SLOT_PTR(Man, arg0->unk2C)->unk264, 0xFFFFE);
        n = func_80132374(arg0, NULL, 1);
        n += func_800EBA84(SLOT_PTR(void, arg0->unk2C), SLOT_PTR(Man, arg0->unk2C)->unk24, 0x155, 0x200);
        if (n == 2) {
            if (!(SLOT_PTR(Man, arg0->unk2C)->unk8A & 8)) {
                func_8012F848(SLOT_PTR(void, arg0->unk2C), 0x2F88, 2);
            }
            SLOT_PTR(Man, arg0->unk2C)->unk18++;
        }
        break;
    case 3:
        if (SLOT_PTR(Man, arg0->unk2C)->unkA2 <= 0 || (SLOT_PTR(Man, arg0->unk2C)->unk8A & 8)) {
            if (SLOT_PTR(Man, arg0->unk2C)->unkEB & 0x20) {
                if ((arg0->unk20 & 2) && (SLOT_PTR(Man, arg0->unk2C)->unk82 & 5)) {
                    func_8012EB34(&SLOT_PTR(Man, arg0->unk30)->unkFC, &SLOT_PTR(Man, arg0->unk2C)->unkFC, &delta);
                    D_80159460[arg0->unk0].offset.x = 0.0f;
                    D_80159460[arg0->unk0].offset.y = 0.0f;
                    D_80159460[arg0->unk0].offset.z = delta.len.y;
                    D_80159460[arg0->unk0].angle = delta.ang.y;
                    func_800EB948(SLOT_PTR(Man, arg0->unk2C), 6);
                } else {
                    func_800EB7DC(SLOT_PTR(void, arg0->unk2C), 0x36, SLOT_PTR(void, arg0->unk30), 0x37);
                    SLOT_PTR(Man, arg0->unk2C)->unk18 = 3;
                    SLOT_PTR(Man, arg0->unk30)->unk18 = 1;
                }
            } else {
                func_800EB948(SLOT_PTR(Man, arg0->unk2C), -1);
            }
        }
        break;
    case 4:
        func_8012C9B0(SLOT_PTR(Man, arg0->unk2C), SLOT_PTR(Man, arg0->unk30), 0, 4.0f, 0, 0xFFFFE);
        if (func_80136D90(SLOT_PTR(Man, arg0->unk2C), SLOT_PTR(Man, arg0->unk30))) {
            SLOT_PTR(Man, arg0->unk2C)->unk9C |= 2;
            func_8012F848(SLOT_PTR(void, arg0->unk2C), func_80130878(SLOT_PTR(Man, arg0->unk30), 1), 2);
        } else {
            SLOT_PTR(Man, arg0->unk2C)->unk9C |= 1;
            func_8012F848(SLOT_PTR(void, arg0->unk2C), func_80130878(SLOT_PTR(Man, arg0->unk2C), 0), 2);
            SLOT_PTR(Man, arg0->unk2C)->unk18++;
        }
        break;
    case 5:
        func_800EE1E4(SLOT_PTR(void, arg0->unk2C));
        func_8012C9B0(SLOT_PTR(Man, arg0->unk2C), SLOT_PTR(Man, arg0->unk30), 0, 4.0f, 0, 0xFFFFE);
        func_8012F660(arg0, 0x2480);
        break;
    case 6:
        SLOT_PTR(Man, arg0->unk2C)->unk9C |= 4;
        anim = (SLOT_PTR(Man, arg0->unk2C)->unkEB & 1) ? 0x3026 : 0x302E;
        if (SLOT_PTR(Man, arg0->unk2C)->unkEB & 2) {
            anim += 0x10;
        }
        func_8012F848(SLOT_PTR(void, arg0->unk2C), anim, 0);
        func_8012C974(SLOT_PTR(Man, arg0->unk2C), SLOT_PTR(Man, arg0->unk30), 0, 4.0f, 0xFFFFE);
        if (SLOT_PTR(Man, arg0->unk2C)->unkA2 <= 0) {
            func_8012F848(SLOT_PTR(void, arg0->unk2C), SLOT_PTR(Man, arg0->unk2C)->unkA6 + 2, 0);
            SLOT_PTR(Man, arg0->unk2C)->unk18++;
        }
        break;
    case 7:
        if (!(SLOT_PTR(Man, arg0->unk30)->unk9C & 0x10)) {
            n = 0;
            side = func_80132F28(arg0->unk20);
            if (side != 0) {
                angle = func_8012E294(SLOT_PTR(Man, arg0->unk2C)->unk10C, D_8014D238[side - 1]);
                if (func_8012E0DC(angle) < 0x600) {
                    if (angle < 0) {
                        angle = -0xE;
                    } else {
                        angle = 0xE;
                    }
                    SLOT_PTR(Man, arg0->unk2C)->unk10C = func_8012E13C(SLOT_PTR(Man, arg0->unk2C)->unk10C, angle);
                    SLOT_PTR(Man, arg0->unk30)->unk10C = func_8012E13C(SLOT_PTR(Man, arg0->unk30)->unk10C, angle);
                    D_80159460[arg0->unk0].angle = func_8012E13C(D_80159460[arg0->unk0].angle, angle);
                    n = 1;
                }
            }
            func_8012E374(&SLOT_PTR(Man, arg0->unk30)->unkFC, &D_80159460[arg0->unk0].offset, D_80159460[arg0->unk0].angle, &pos);
            pos.y = SLOT_PTR(Man, arg0->unk2C)->unkFC.y;
            func_8012ECA0(&SLOT_PTR(Man, arg0->unk2C)->unkFC, &pos, &move);
            func_80131BD0(SLOT_PTR(void, arg0->unk2C), &move);
            if (n) {
#ifdef TARGET_PC
                func_8012EAC4(SLOT_PTR(Man, arg0->unk2C)->unk10C, 2.0f, &move.x);
#else
                func_8012EAC4(arg0->unk2C->unk10C, 2.0f, &move);
#endif
                func_80131BD0(SLOT_PTR(void, arg0->unk2C), &move);
                func_80131BD0(SLOT_PTR(void, arg0->unk30), &move);
            }
        }
        if (SLOT_PTR(Man, arg0->unk2C)->unkA2 <= 0) {
            if (!(arg0->unk20 & 2)) {
                SLOT_PTR(Man, arg0->unk30)->unk9C |= 8;
            }
            if (SLOT_PTR(Man, arg0->unk30)->unk9C & 0x18) {
                SLOT_PTR(Man, arg0->unk2C)->unk9C |= 0x20;
                func_8012F848(SLOT_PTR(void, arg0->unk2C), SLOT_PTR(Man, arg0->unk2C)->unkA6 + 4, 1);
                SLOT_PTR(Man, arg0->unk2C)->unk18++;
            } else {
                func_8012F980(SLOT_PTR(void, arg0->unk2C), SLOT_PTR(Man, arg0->unk2C)->unkA6, 1);
            }
        }
        SLOT_PTR(Man, arg0->unk2C)->unk98 = func_8012C974(SLOT_PTR(Man, arg0->unk2C), SLOT_PTR(Man, arg0->unk30), 0, 1.0f, 0xFFFFE);
        break;
    case 8:
        func_8012CA7C(SLOT_PTR(void, arg0->unk2C), SLOT_PTR(void, arg0->unk30), 0, 0);
        func_8012F660(arg0, 0);
        break;
    }
}
