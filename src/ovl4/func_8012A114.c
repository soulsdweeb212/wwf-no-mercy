#include "common.h"

typedef struct Vec3 { f32 x, y, z; } Vec3;
typedef struct Man {
    char pad0[0x78];
    s32 unk78;
    char pad7C[0x54];
    s16 unkD0;
    char padD2[0x3A];
    s32 unk10C;
    char pad110[0x10];
    Vec3 unk120;
    char pad12C[0x16C];
    s32 unk298;
    char pad29C[4];
    Vec3 unk2A0;
    char pad2AC[4];
    s32 unk2B0;
} Man;
typedef struct Task {
    char pad0[0x2C];
    Man *unk2C;
    Man *unk30;
} Task;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E13C */
s32 func_8012E13C(s32, s32);
#endif
s32 func_8012E294(s32, s32);
void func_8012E374(Vec3 *, Vec3 *, s32, Vec3 *);
void func_800EBB28(Man *, Vec3 *, Vec3 *, s32);
void func_800EBBB4(Man *);

void func_8012A114(Task *arg0) {
    Vec3 pos;
    s32 angle;

    arg0->unk2C->unk2A0.x = 0;
    arg0->unk2C->unk2A0.y = 0;
    arg0->unk2C->unk2A0.z = 0;
    if (arg0->unk2C->unk78 & 0x1000) {
        if (arg0->unk2C->unk78 & 8) {
            arg0->unk2C->unk2A0.z = 100.0f;
        } else {
            arg0->unk2C->unk2A0.z = 80.0f;
        }
        if (arg0->unk2C->unk78 & 0x8000) {
            arg0->unk2C->unk2A0.x = -50.0f;
            angle = 0x6AB;
        } else {
            arg0->unk2C->unk2A0.x = 50.0f;
            angle = 0x955;
        }
    }
    if (arg0->unk2C->unk78 & 0x2000) {
        arg0->unk2C->unk2A0.z = -80.0f;
        if (arg0->unk2C->unk78 & 0x8000) {
            arg0->unk2C->unk2A0.x = 50.0f;
            angle = -0x155;
        } else {
            arg0->unk2C->unk2A0.x = -50.0f;
            angle = 0x155;
        }
    }
    if (arg0->unk2C->unk78 & 0x4000) {
        arg0->unk2C->unk2A0.x = 0;
        if (arg0->unk2C->unk78 & 0x80) {
            arg0->unk2C->unk2A0.z = -80.0f;
            angle = 0;
        } else {
            arg0->unk2C->unk2A0.z = 80.0f;
            angle = 0x800;
        }
    }
    arg0->unk2C->unk2B0 = func_8012E13C(arg0->unk30->unk10C, angle);
    func_8012E374(&arg0->unk30->unk120, &arg0->unk2C->unk2A0, arg0->unk30->unk10C, &pos);
    pos.y = arg0->unk2C->unk120.y;
    func_800EBB28(arg0->unk2C, &arg0->unk2C->unk120, &pos, 10);
    func_800EBBB4(arg0->unk2C);
    arg0->unk2C->unk298 = func_8012E294(arg0->unk2C->unk2B0, arg0->unk2C->unk10C) / 10;
    arg0->unk2C->unkD0 = 0;
}
