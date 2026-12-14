#include "common.h"

typedef struct S10 {
    s32 unk0;
    char pad4[4];
    s32 unk8;
    char padC[4];
} S10;
typedef struct S34 {
    char pad0[0x34];
} S34;
#ifdef TARGET_PC
typedef SceneNode SDC; /* PC: port.h's record, which is larger than on the N64 */
#else
typedef struct SDC {
    char pad0[0xDC];
} SDC;
#endif
typedef struct S270 {
    char pad0[0x270];
} S270;
typedef struct S1130 {
    char pad0[0x1130];
} S1130;
typedef struct S410 {
    char pad0[0x410];
} S410;
typedef struct S40 {
    char pad0[6];
    s8 unk6;
    char pad7[2];
    s8 unk9;
    char padA[0x2C];
    s8 unk36;
    char pad37[9];
} S40;
extern u16 D_800484F0;
extern s16 D_80070D12[];
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80070D20 */
extern S10 D_80070D20[];
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80070D60 */
extern S410 D_80070D60[];
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80071DA0 */
extern S1130 D_80071DA0[];
#endif
extern s8 D_80076260[];
extern s16 D_80076264[];
extern u8 D_8007626C[];
extern s16 D_80076270[];
extern s8 D_80076278[];
extern s8 D_80076CF0[];
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80076CF8 */
extern s32 D_80076CF8[][2];
#endif
extern s8 D_80091CB4;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80091CC0 */
extern SDC D_80091CC0[][28];
#endif
extern u8 D_80097FD8;
extern s8 D_800A10D9[];
#ifndef TARGET_PC /* on PC, port_decls.h declares D_800A4050 */
extern S34 D_800A4050[][28];
#endif
extern s8 D_800A84F0[];
extern s8 D_800A8970;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_800A8980 */
extern S270 D_800A8980[];
#endif
extern s32 D_801594D8;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000093C */
void func_8000093C(s32);
#endif
void func_80001684(SDC *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000A900 */
s32 func_8000A900(s16, s16);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000AA24 */
s16 func_8000AA24(s16, s16);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000C548 */
void func_8000C548(SDC *, S34 *, s32, f32, f32, f32);
#endif
#ifdef TARGET_PC
void func_8001089C(void *, u16, u16);
#else
void func_8001089C(S10 *, s32, s32);
#endif
void func_800148F0(s16, S40 *, s16);
#ifdef TARGET_PC
void func_80015388(void *, void *);
#else
void func_80015388(S1130 *, S410 *);
#endif
void func_80016464(S270 *, s16, s32);
void func_8001A4A4(s16, s16, S40 *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8001AC44 */
void func_8001AC44(s32, S40 *);
#endif

void func_800140B4(s16 p, s16 arg1, s16 arg2) {
    S40 sp18;
    u32 i;
    u32 j;
    SDC *joint;
#ifdef TARGET_PC
    ModelPart *o;
#else
    S34 *o;
#endif
    S270 *e;

    if (D_800484F0 != 0) {
        D_800484F0 = 0;
        for (i = 0; i < 4; i++) {
            D_80076264[i] = -1;
            D_8007626C[i] = 0xFF;
            D_80076270[i] = -1;
            D_80076278[i] = -1;
            D_800A10D9[i] = 0;
            D_800A84F0[i] = 0x32;
#ifdef TARGET_PC
            D_80070D20[i].vtx = NULL;
            D_80070D20[i].cmd = NULL;
#else
            D_80070D20[i].unk0 = 0;
            D_80070D20[i].unk8 = 0;
#endif
            D_80070D12[i] = 0;
            for (j = 0; j < 2; j++) {
#ifdef TARGET_PC
                /* PC: the N64 code runs i to 3, so it also clears the next row, and for p 3 the eight bytes behind
                 * the table, which no symbol names. The PC stays inside the table. */
                if (p * 2 + i < 8) {
                    D_80076CF8[p + i / 2][i % 2] = NULL;
                }
#else
                D_80076CF8[p][i] = 0;
#endif
            }
            D_80076CF0[p] = 0;
        }
    }
    i = 0;
    o = D_800A4050[p];
    joint = D_80091CC0[p];
    D_80076264[p] = arg1;
    D_80076270[p] = arg1;
    D_8007626C[p] = arg2;
    for (; i < 0x1C; joint++) {
        func_8000C548(joint, o, 4, 0.0f, 0.0f, 0.0f);
        o++;
        i++;
        func_80001684(joint, 0);
    }
    func_8001089C(&D_80070D20[p], 0x384, 0x514);
    D_80070D12[p] = arg2;
    if (arg1 > 0) {
        func_8001AC44(func_8000A900(arg1, arg2), &sp18);
    } else {
        func_8001A4A4(arg1, arg2, &sp18, 0);
    }
    if (D_80097FD8 == 2) {
        sp18.unk36 = 1;
        sp18.unk9 = 0x17;
        sp18.unk6 = 0xC;
        D_80091CB4 = 0;
    } else {
        sp18.unk9 = 0;
        D_80091CB4 = 1;
    }
    if (D_801594D8 != 0) {
        D_800A8970 = 1;
    } else {
        D_800A8970 = 0;
    }
    func_800148F0(p, &sp18, func_8000AA24(arg1, arg2));
    D_80091CB4 = 1;
    for (i = 0; i < 2; i++) {
        if (D_80076CF8[p][i] != 0) {
            func_8000093C(D_80076CF8[p][i]);
            D_80076CF8[p][i] = 0;
        }
    }
#ifdef TARGET_PC
    e = (S270 *)D_800A8980 + p; /* PC: these records hold no address and have the N64's layout */
#else
    e = &D_800A8980[p];
#endif
    func_80016464(e, p, 0);
    func_80016464(e, p, 1);
#ifdef TARGET_PC
    func_80015388(D_80071DA0[p], D_80070D60[p]);
#else
    func_80015388(&D_80071DA0[p], &D_80070D60[p]);
#endif
    D_80076260[p] = 1;
}
