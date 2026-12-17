#include "common.h"

typedef struct {
    u8 pad0[0x254];
    f32 unk254;
    f32 unk258;
    f32 unk25C;
    s32 unk260;
    s16 unk264;
    s16 unk266;
    s16 unk268;
    u16 unk26A;
    s16 unk26C;
    s16 unk26E;
    u8 pad270[0x78];
    s8 unk2E8;
    u8 pad2E9[9];
    s16 unk2F2;
    s16 unk2F4;
    s16 unk2F6;
    s16 unk2F8;
    s16 unk2FA;
    s16 unk2FC;
    s16 unk2FE;
    s16 unk300;
    u8 pad302[6];
    s32 unk308;
    s16 unk30C;
    u8 pad30E[0xA];
} Obj;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    s32 rot;
} Vec;

f32 sqrtf(f32);
void func_80035D50(f32 (*)[4], f32, f32, f32, f32, f32, f32, f32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80038B20 */
void func_80038B20(f32 (*)[4], f32, f32, f32, f32 *, f32 *, f32 *);
#endif
s32 func_800DF040_ovl1(s32, s32);
s32 func_8010F058_ovl2(s32, s32, s32);
extern Obj *D_80106128;
extern s32 D_80106450[];
extern Vec D_8015C890[];
extern s16 D_8015CCCC[];

/* func_8011E5D8_ovl2 - name: walkWrestlerToMark(index)
 *
 * Walks a wrestler towards his mark (D_8015C890) at the speed his action (D_8015CCCC) gives, turning him towards it,
 * and once there turns him to the mark's angle and sets D_80106450 to 2.
 */
void func_8011E5D8_ovl2(s32 arg0) {
    f32 m[4][4];
    Obj *p = &D_80106128[arg0];
    Vec *v = &D_8015C890[arg0];
    s32 spd;
    s32 dx;
    s32 dy;
    s32 dz;
    s32 d;
    s32 ang;
    s32 done;

    switch (D_8015CCCC[arg0]) {
    case 0x16:
        spd = 12;
        break;
    case 0xA:
    case 0x22:
    case 0x28:
        spd = 4;
        break;
    default:
        return;
    }
    dx = v->x - p->unk254;
    dz = v->z - p->unk25C;
    dy = v->y - p->unk258;
    d = 0;
    ang = func_800DF040_ovl1(dx, dz);
    if (ang >= 0) {
        p->unk260 = func_8010F058_ovl2(p->unk260, ang, 0x40);
        d = sqrtf(dx * dx + dz * dz);
        done = d < spd;
        if (spd < d) {
            d = spd;
        }
        ang += p->unk260;
        ang /= 2;
    } else {
        done = 1;
        ang = p->unk260;
    }
    func_80035D50(m, 0.0f, ang * (360.0 / 4096), 0.0f, 1.0f, p->unk254, p->unk258, p->unk25C);
    func_80038B20(m, 0.0f, dy, d, &p->unk254, &p->unk258, &p->unk25C);
    if (done != 0) {
        p->unk260 = func_8010F058_ovl2(p->unk260, v->rot, 0x80);
        if (p->unk260 != v->rot) {
            done = 0;
        }
        if (done != 0) {
            D_80106450[arg0] = 2;
        }
    }
}
