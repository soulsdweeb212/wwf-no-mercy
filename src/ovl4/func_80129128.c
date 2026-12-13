#include "common.h"

typedef struct Vec3 { f32 x, y, z; } Vec3;
typedef struct Delta {
    Vec3 unk0;
    Vec3 unkC;
    Vec3 unk18;
} Delta;                                 /* 0x24 */
typedef struct Place {
    Vec3 offset;
    s32 unkC;
    s32 angle;
    s32 unk14;
} Place;                                 /* 0x18 */
typedef struct Move {
    char pad0[0x20];
    s32 unk20;
} Move;                                  /* 0x24 */
typedef struct Man {
    s32 unk0;
    char pad4[0x14];
    s32 unk18;
    char pad1C[0x64];
    u16 unk80;
    char pad82[0x8];
    u16 unk8A;
    char pad8C[0x10];
    u16 unk9C;
    char pad9E[0x4];
    s16 unkA2;
    s16 unkA4;
    char padA6[0x26];
    s16 unkCC;
    char padCE[0x22];
    u8 unkF0;
    char padF1[0xB];
    Vec3 unkFC;
    char pad108[0x4];
    s32 unk10C;
    char pad110[0x10];
    Vec3 unk120;
    char pad12C[0x16C];
    s32 unk298;
    char pad29C[0x58];
    u8 unk2F4;
    char pad2F5[0x3];
    u8 unk2F8;
    char pad2F9[0xB];
    s8 unk304;
    char pad305[0x3];
    s16 unk308;
    char pad30A[0x6];
    Move *unk310;
    char pad314[0x44];
} Man;                                   /* 0x358 */
typedef struct Task {
    s32 unk0;
    s32 unk4;
    char pad8[0x24];
    Man *unk2C;
    Man *unk30;
} Task;

extern u8 D_800A5720[][0x224];
extern Vec3 D_8014D1A8[4];
extern u16 D_8014D218[4];
extern Place D_801592F0[4];

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB5E0 */
void func_800EB5E0(Man *, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EBA84 and func_800EC698 */
s32 func_800EBA84(Man *, s32, s32, s32);
void func_800EC698(Man *, s32, s32);
#endif
void func_800EC8EC(Man *, Man *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80112074 */
void func_80112074(Man *, Man *);
#endif
s32 func_80129B10(Man *, Man *);
void func_80129E30(Man *, Man *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012BE50 */
s32 func_8012BE50(Vec3 *, s32);
#endif
s32 func_8012C974(Man *, Man *, s32, f32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012CA7C and func_8012E13C */
void func_8012CA7C(Man *, Man *, s32, s32);
s32 func_8012E13C(s32, s32);
#endif
s32 func_8012E294(s32, s32);
void func_8012E374(Vec3 *, Place *, s32, Vec3 *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EA74 and func_8012EA9C */
f32 func_8012EA74(Vec3 *, Vec3 *);
s32 func_8012EA9C(Vec3 *, Vec3 *);
#endif
f32 func_8012EB34(Vec3 *, Vec3 *, Delta *);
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
s32 func_80130878(Man *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80131BD0 */
void func_80131BD0(Man *, Vec3 *);
#endif

void func_80129128(Task *arg0) {
    Delta delta;
    Vec3 pos;
    Vec3 move;
    s32 angle;
    s32 corner;
    u16 wall;

    arg0->unk2C->unk80 |= 1;
    arg0->unk2C->unk8A |= 0x2000;
    switch (arg0->unk2C->unk18) {
    case 0:
        func_8012F848(arg0->unk2C, func_80130878(arg0->unk2C, 0), 2);
        D_801592F0[arg0->unk0].offset.x = 0.0f;
        D_801592F0[arg0->unk0].offset.y = 0.0f;
        D_801592F0[arg0->unk0].offset.z = func_8012EA74(&arg0->unk2C->unkFC, &arg0->unk30->unkFC);
        D_801592F0[arg0->unk0].angle = func_80129B10(arg0->unk2C, arg0->unk30);
        arg0->unk2C->unk298 = func_8012E294(D_801592F0[arg0->unk0].angle, arg0->unk2C->unk10C) / arg0->unk2C->unkA2;
        arg0->unk2C->unk18++;
        /* fallthrough */
    case 1:
        if (!(arg0->unk2C->unk9C & 0x40)) {
            func_8012C974(arg0->unk2C, arg0->unk30, 0, 1.0f, 2);
            arg0->unk2C->unk10C = func_8012E13C(arg0->unk2C->unk10C, arg0->unk2C->unk298);
            arg0->unk30->unk10C = func_8012E13C(arg0->unk2C->unk10C, 0x800);
            func_8012E374(&arg0->unk2C->unkFC, &D_801592F0[arg0->unk0], arg0->unk2C->unk10C, &pos);
            pos.y = arg0->unk30->unkFC.y;
            func_8012ECA0(&arg0->unk30->unkFC, &pos, &move);
            func_80131BD0(arg0->unk30, &move);
        }
        if (arg0->unk2C->unkA4 == arg0->unk2C->unk2F8 && (arg0->unk30->unkF0 & 2)) {
            func_8012F848(arg0->unk2C, func_80130878(arg0->unk30, 1), 1);
            func_800EB5E0(arg0->unk2C, 0x56);
            arg0->unk2C->unk9C |= 8;
            arg0->unk2C->unk0 = arg0->unk4;
        } else if (arg0->unk2C->unkA2 <= 0) {
            func_800EC8EC(arg0->unk2C, arg0->unk30);
            func_80112074(arg0->unk2C, arg0->unk30);
            func_800EC698(arg0->unk2C, arg0->unk2C->unk304, D_800A5720[arg0->unk2C->unk304][arg0->unk2C->unk308] + 0x124);
            func_8012F848(arg0->unk2C, func_80130878(arg0->unk2C, 0), 3);
            arg0->unk2C->unk18++;
        }
        break;
    case 2:
        func_8012EB34(&arg0->unk2C->unkFC, &arg0->unk30->unkFC, &delta);
        D_801592F0[arg0->unk0].offset.x = 0.0f;
        D_801592F0[arg0->unk0].offset.y = 0.0f;
        D_801592F0[arg0->unk0].offset.z = delta.unkC.y;
        D_801592F0[arg0->unk0].angle = func_8012E294(delta.unk18.y, arg0->unk2C->unk10C);
        func_80129E30(arg0->unk2C, arg0->unk30);
        arg0->unk2C->unk18++;
        break;
    case 3:
        if (arg0->unk2C->unkA2 <= 0) {
            func_8012F980(arg0->unk2C, func_80130878(arg0->unk2C, 0), 0);
        }
        if ((arg0->unk2C->unk310->unk20 & 0x1000) && !(arg0->unk2C->unk9C & 0x40)) {
            angle = func_8012EA9C(&arg0->unk2C->unk120, &D_8014D1A8[arg0->unk2C->unkCC]);
            if (arg0->unk2C->unk310->unk20 & 0x20000) {
                angle = func_8012E13C(angle, 0x800);
            }
            func_800EBA84(arg0->unk2C, angle, 0x16, 0);
            arg0->unk30->unk10C = func_8012E13C(arg0->unk2C->unk10C, 0x800);
            angle = func_8012E13C(arg0->unk2C->unk10C, D_801592F0[arg0->unk0].angle);
            func_8012E374(&arg0->unk2C->unkFC, &D_801592F0[arg0->unk0], angle, &pos);
            pos.y = arg0->unk30->unkFC.y;
            func_8012ECA0(&arg0->unk30->unkFC, &pos, &move);
            func_80131BD0(arg0->unk30, &move);
        }
        func_80129E30(arg0->unk2C, arg0->unk30);
        if (arg0->unk2C->unk310->unk20 & 0x1000) {
            if (!(arg0->unk2C->unk310->unk20 & 0x40000)) {
                corner = func_8012BE50(&arg0->unk2C->unk120, 1);
                if (corner != -1 && corner == arg0->unk2C->unkCC) {
                    arg0->unk2C->unk9C |= 1;
                }
            }
            if (!(arg0->unk2C->unk9C & 0x40)) {
                func_8012C974(arg0->unk2C, arg0->unk30, 0, 1.0f, 2);
            }
        } else {
            wall = func_8012C974(arg0->unk2C, arg0->unk30, 0, 1.0f, 2);
            if (wall != 0) {
                if (D_8014D218[arg0->unk2C->unkCC] & wall) {
                    arg0->unk2C->unk9C |= 1;
                }
            }
        }
        if (arg0->unk2C->unk9C & 1) {
            arg0->unk2C->unk9C |= 2;
            func_8012F848(arg0->unk2C, func_80130878(arg0->unk2C, 2), 3);
            arg0->unk2C->unk18++;
        }
        break;
    case 4:
        if (arg0->unk2C->unk2F4 != 1 && !(arg0->unk2C->unk9C & 0x40)) {
            func_8012CA7C(arg0->unk2C, arg0->unk30, 0, 0);
        }
        func_8012F660(arg0, 0);
        break;
    }
}
