#include "common.h"

typedef struct Vec3 { f32 x, y, z; } Vec3;
typedef struct Delta {
    Vec3 unk0;
    Vec3 unkC;
    Vec3 unk18;
} Delta;
typedef struct Man {
    char pad0[0xFC];
    Vec3 unkFC;
    char pad108[0x15C];
    Vec3 unk264;
    Vec3 unk270;
    Vec3 unk27C;
    char pad288[0x34];
    f32 unk2BC;
    f32 unk2C0;
} Man;

typedef struct Task {
    char pad0[0x2C];
    SLOT_OF(Man) unk2C;
    SLOT_OF(Man) unk30;
} Task;

extern f32 D_8014DBE0[19];

s32 func_8012E0DC(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E13C */
s32 func_8012E13C(s32, s32);
#endif
s32 func_8012E294(s32, s32);
void func_8012E374(Vec3 *, Vec3 *, s32, Vec3 *);
f32 func_8012EB34(Vec3 *, Vec3 *, Delta *);

#ifdef TARGET_PC
s16 func_80132374(void *arg0, void *arg1, s32 step) {
    /* PC: port_decls.h declares the records void *, because each caller has types of its own for them. */
    Task *task = arg0;
    Vec3 *target = arg1;
#else
s16 func_80132374(Task *task, Vec3 *target, s32 step) {
#endif
    f32 weight[3];
    Vec3 off;
    Delta delta;
    Man *man;
    s32 angle;
    s32 n;
    f32 dist;
    f32 frames;

    man = SLOT_PTR(Man, task->unk2C);
    if (step == 0) {
        func_8012EB34(&SLOT_PTR(Man, task->unk30)->unkFC, &man->unkFC, &delta);
        angle = delta.unk18.y;
        dist = delta.unkC.y;
        func_8012EB34(&SLOT_PTR(Man, task->unk30)->unkFC, target, &delta);
        off.x = 0.0f;
        off.y = 0.0f;
        off.z = (dist + delta.unkC.y) * 0.5;
        angle = func_8012E13C(delta.unk18.y, func_8012E294(angle, delta.unk18.y) / 2);
        func_8012E374(&SLOT_PTR(Man, task->unk30)->unkFC, &off, angle, &man->unk270);
        man->unk270.y = man->unkFC.y;

        func_8012EB34(&man->unk270, &man->unkFC, &delta);
        dist = delta.unkC.y;
        angle = func_8012E13C(delta.unk18.y, 0x800);
        off.x = 0.0f;
        off.y = 0.0f;
        off.z = delta.unkC.y;
        func_8012E374(&man->unkFC, &off, delta.unk18.y, &man->unk264);
        man->unk264.y = man->unkFC.y;

        func_8012EB34(&man->unk270, target, &delta);
        dist += delta.unkC.y;
        n = func_8012E0DC(func_8012E294(angle, delta.unk18.y)) / 113;
        off.x = 0.0f;
        off.y = 0.0f;
        off.z = delta.unkC.y;
        func_8012E374(target, &off, delta.unk18.y, &man->unk27C);
        man->unk27C.y = man->unkFC.y;

        frames = dist * D_8014DBE0[n] * (1.0 / 6);
        man->unk2BC = 0.0f;
        man->unk2C0 = 1.0 / frames;
        return frames + 1.0;
    }
    if (man->unk2BC >= 1.0) {
        man->unk2BC = 1.0f;
    }
    weight[0] = (1.0 - man->unk2BC) * (1.0 - man->unk2BC) * 0.5;
    weight[1] = (1.0 - man->unk2BC) * man->unk2BC + 0.5;
    weight[2] = man->unk2BC * man->unk2BC * 0.5;
    man->unkFC.x = weight[0] * man->unk264.x + weight[1] * man->unk270.x + weight[2] * man->unk27C.x;
    man->unkFC.z = weight[0] * man->unk264.z + weight[1] * man->unk270.z + weight[2] * man->unk27C.z;
    if (man->unk2BC >= 1.0) {
        return 1;
    }
    man->unk2BC += man->unk2C0;
    return 0;
}
