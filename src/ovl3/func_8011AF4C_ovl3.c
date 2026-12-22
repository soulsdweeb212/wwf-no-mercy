#include "common.h"

typedef struct {
    u8 pad0[0x2F4];
    s16 unk2F4;
    u8 pad2F6[0x22];
} Man;

typedef struct {
    u8 pad0[0x54];
    f32 unk54;
    f32 unk58;
    f32 unk5C;
    u8 pad60[0xAC4];
} Fighter;

typedef struct {
    f32 m[4][4];
} Mtx;

typedef struct {
    s16 x, y, z, angle;
} Place;

extern Man *D_80106128;
extern s32 D_80104CD0;
extern Fighter D_800A11AC[];
extern Place D_80105B18[][2];
extern s16 D_80105B48;
extern s16 D_80105B4C;
void func_80035D50(Mtx *, f32, f32, f32, f32, f32, f32, f32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80038B20 */
void func_80038B20(Mtx *, f32, f32, f32, f32 *, f32 *, f32 *);
#endif
f32 func_80011A78(s32);

void func_8011AF4C_ovl3(s32 arg0, s32 arg1) {
    f32 v[3];
    Mtx m;
    Fighter *fighter = &D_800A11AC[arg0];
    Man *man = &D_80106128[arg0];

    if (arg1 == 0) {
        D_80105B18[arg0][0].x = D_80105B18[arg0][1].x;
        D_80105B18[arg0][0].y = D_80105B18[arg0][1].y;
        D_80105B18[arg0][0].z = D_80105B18[arg0][1].z;
        D_80105B18[arg0][0].angle = D_80105B18[arg0][1].angle;
    } else {
        func_80035D50(&m, 0.0f, -(D_80104CD0 + 0x400) * 360 * (1.0 / 4096), 0.0f, 1.0f, 0.0f, 0.0f, 0.0f);
        func_80038B20(&m, fighter->unk54 - D_80105B48, 0.0f, fighter->unk5C - D_80105B4C, &v[0], &v[1], &v[2]);
        D_80105B18[arg0][0].x = v[0];
        D_80105B18[arg0][0].z = v[2];
        D_80105B18[arg0][0].angle = D_80105B18[arg0][1].angle + func_80011A78(man->unk2F4) * (4096.0f / 360.0f);
    }
}
