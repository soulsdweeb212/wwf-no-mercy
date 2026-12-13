#include "common.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct Body {
    Vec3 unk0;                           /* half axes */
    Vec3 unkC;                           /* centre */
    s32 unk18;                           /* angle */
} Body;                                  /* 0x1C */
typedef struct Near {
    s32 unk0;                            /* man, item + 100, -1 = none */
    s32 unk4;                            /* angle to it */
    f32 unk8;                            /* distance */
    Body unkC;
} Near;                                  /* 0x28 */
typedef struct Man {
    char pad0[0x14];
    s32 unk14;
    char pad18[0x2C];
    s32 unk44;
    char pad48[0x1C];
    s32 unk64;
    char pad68[0x18];
    u16 unk80;
    u16 unk82;
    char pad84[6];
    u16 unk8A;
    char pad8C[0x5D];
    u8 unkE9;
    char padEA[0x22];
    s32 unk10C;
    char pad110[0x248];
} Man;                                   /* 0x358 */

extern Man D_80159990[4];
void func_800EBD2C(Man *, Near *);
s32 func_8012E0DC(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E13C */
s32 func_8012E13C(s32, s32);
#endif
s32 func_8012E294(s32, s32);
f32 func_8012E434(Body *, Vec3 *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EAC4 and func_8012ED0C */
void func_8012EAC4(s32, f32, Vec3 *);
f32 func_8012ED0C(f32, f32);
#endif
void func_8012EDCC(Vec3 *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EE14 */
Vec3 *func_8012EE14(Vec3 *, Vec3 *, Vec3 *);
#endif
void func_8012EE4C(Vec3 *, f32, Vec3 *);
s32 func_80130170(Man *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80131BD0 */
void func_80131BD0(Man *, Vec3 *);
#endif

#ifdef TARGET_PC
s32 func_8012C474(void *arg0, void *partner, f32 scale, u16 dirs, s32 skip, s32 mode) {
    Man *man = arg0; /* PC: port_decls.h declares the two records void *, as the callers have types of their own */
#else
s32 func_8012C474(Man *man, Man *partner, f32 scale, u16 dirs, s32 skip, s32 mode) {
#endif
    Vec3 v;
    Vec3 sum;
    Near list[11];                       /* [10] = the man himself */
    Man *other;
    s32 hit;
    s32 i;
    s32 angle;
    f32 reach;
    f32 depth;

    if (dirs == 0) {
        dirs = 0xF00;
    }
    func_800EBD2C(man, list);
    hit = -1;
    sum.x = 0.0f;
    sum.y = 0.0f;
    sum.z = 0.0f;
    for (i = 0; i < 10; i++) {
        if (list[i].unk0 == -1) {
            continue;
        }
        if (list[i].unk0 == skip) {
            continue;
        }
        reach = func_8012E434(&list[10].unkC, &list[i].unkC.unkC);
        reach += func_8012E434(&list[i].unkC, &list[10].unkC.unkC);
        depth = -1.0f;
        if (list[i].unk0 < 4) {
            other = &D_80159990[list[i].unk0];
            if (other->unk80 & 8) {
                reach += 20.0;
            } else if (((other->unk8A & 0x2000) || (other->unk82 & 0x400)) && !(other->unk8A & 0x4000)
                       && func_80130170(other)) {
                reach += 20.0;
            }
        }
        if (list[i].unk8 <= reach) {
            depth = reach - list[i].unk8;
        }
        if (depth == -1.0) {
            continue;
        }
        if (mode != 0) {
            if (man->unk82 & 0x400) {
                func_8012EAC4(func_8012E13C(list[i].unk4, 0x800), depth, &v);
                if (man->unk64 & 1) {
                    v.y = v.x;
                    v.x = 0.0f;
                } else {
                    v.y = v.z;
                    v.z = 0.0f;
                }
                v.x /= scale;
                v.z /= scale;
                v.y /= scale;
                if (man->unk14 == 0x6E) {
                    v.y = 0.0f;
                }
                func_80131BD0(man, &v);
                if (partner != NULL) {
                    func_80131BD0(partner, &v);
                }
            } else {
                if (func_8012E0DC(func_8012E294(man->unk10C, list[i].unk4)) < 0x200) {
                    angle = man->unk10C;
                } else {
                    angle = list[i].unk4;
                }
                if (mode == 2) {
                    if (list[i].unk0 < 4 && (other->unkE9 & 0x10)) {
                        angle = list[i].unk4;
                    } else {
                        angle = func_8012E13C(list[i].unk4, -0x200);
                    }
                }
                func_8012EAC4(func_8012E13C(angle, 0x800), depth, &v);
                if (dirs & 0x300) {
                    v.x /= scale;
                } else {
                    v.x = 0.0f;
                }
                if (dirs & 0xC00) {
                    v.z /= scale;
                } else {
                    v.z = 0.0f;
                }
                v.y = 0.0f;
                func_8012EE14(&sum, &v, &sum);
            }
        }
        if (hit == -1) {
            hit = list[i].unk0;
        }
        if (list[i].unk0 >= 100) {
            man->unk44 = list[i].unk0;
        }
    }
    if (hit != -1) {
        if (mode != 0 && !(man->unk82 & 0x400)) {
            if (func_8012ED0C(sum.x, sum.z) >= 15.0) {
                func_8012EDCC(&sum);
                func_8012EE4C(&sum, 7.5f, &sum);
            }
            func_80131BD0(man, &sum);
            if (partner != NULL) {
                func_80131BD0(partner, &sum);
            }
        }
    }
    return hit;
}
