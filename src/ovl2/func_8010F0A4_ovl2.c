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
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18;
} Dst;

void func_80035D50(f32 (*)[4], f32, f32, f32, f32, f32, f32, f32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80038B20 */
void func_80038B20(f32 (*)[4], f32, f32, f32, f32 *, f32 *, f32 *);
#endif
f32 sqrtf(f32);
s32 func_800DF040_ovl1(s32, s32);
void func_800E5D74_ovl1(f32 *, s32);
s32 func_8010EFC4_ovl2(s32, s32, Dst *);
s32 func_8010F058_ovl2(s32, s32, s32);
extern s32 D_801056A8[];
extern s32 D_801056E0;
extern Obj *D_80106128;
extern s32 D_80106450[];
#ifndef TARGET_PC /* on PC, D_80106465 is read as bits 16 to 23 of D_80106464 */
extern u8 D_80106465;
#else
extern s32 D_80106464;
#endif
extern s32 D_80106620[];

/* func_8010F0A4_ovl2 - name: walkAlongPath(wrestler)
 *
 * Moves wrestler (0 to 3) one step along its path (D_80106450[wrestler], at point D_801056A8[wrestler]): turns it
 * towards the next point (func_800DF040_ovl1, func_8010F058_ovl2), moves it up to its speed, and goes on to the next
 * point when it is close. Returns the distance moved.
 */
s32 func_8010F0A4_ovl2(s32 arg0) {
    f32 m[4][4];
    Dst v;
    Obj *o = &D_80106128[arg0];
    s32 n;
    s32 cnt;
    s32 done;
    s32 dist;
    s32 ang;
    s32 dx;
    s32 dy;
    s32 dz;

    if (o->unk2FE == 0x2E3F) {
        n = 0xC;
    } else {
#ifdef TARGET_PC
        /* PC: the N64 reads the byte D_80106465, the second of the s32 D_80106464 in its memory: its bits 16 to 23. */
        n = ((D_80106464 >> 16) & 0xFF) >> 5;
#else
        n = D_80106465 >> 5;
#endif
    }
    if (D_80106450[arg0] < 0) {
        return 0;
    }
    cnt = func_8010EFC4_ovl2(D_80106450[arg0], D_801056A8[arg0], &v);
    done = 0;
    dist = 0;
    if (D_801056A8[arg0] == 0) {
        o->unk254 = (s32)v.unk0;
        o->unk25C = (s32)v.unk8;
        o->unk258 = (s32)v.unk4;
        o->unk260 = (s32)v.unk10 & 0xF00;
        D_801056A8[arg0]++;
        func_8010EFC4_ovl2(D_80106450[arg0], D_801056A8[arg0], &v);
        dx = v.unk0 - o->unk254;
        dz = v.unk8 - o->unk25C;
        ang = func_800DF040_ovl1(dx, dz);
        if (ang >= 0) {
            o->unk260 = ang;
        }
    } else if (D_80106620[arg0] >= cnt || D_80106620[arg0] < cnt - 3) {
        dx = v.unk0 - o->unk254;
        dy = v.unk4 - o->unk258;
        dz = v.unk8 - o->unk25C;
        ang = func_800DF040_ovl1(dx, dz);
        if (D_801056E0 == -4 && dy != 0) {
            if (dy < -4) {
                dy = -4;
            } else if (dy > 4) {
                dy = 4;
            }
            ang = o->unk260;
        } else if (ang >= 0) {
            o->unk260 = func_8010F058_ovl2(o->unk260, ang, 0x40);
            dist = sqrtf(dx * dx + dz * dz);
            if (dist < n) {
                done = 1;
            }
            if (n < dist) {
                dist = n;
            }
            ang += o->unk260;
            ang /= 2;
        } else {
            done = 1;
            ang = o->unk260;
        }
        func_80035D50(m, 0.0f, ang * (360.0 / 4096), 0.0f, 1.0f, o->unk254, o->unk258, o->unk25C);
        func_80038B20(m, 0.0f, dy, dist, &o->unk254, &o->unk258, &o->unk25C);
        if (done != 0) {
            if ((s32)v.unk10 & 0x80) {
                if (o->unk2FE == 0x2E3F) {
                    o->unk2FE = (arg0 & 1) ? 0x31C1 : 0xE1;
                }
                o->unk260 = func_8010F058_ovl2(o->unk260, (s32)v.unk10 & 0xF00, 0x80);
                if (o->unk260 != ((s32)v.unk10 & 0xF00)) {
                    done = 0;
                }
            }
            if (done != 0) {
                if (D_80106620[arg0] >= cnt) {
                    D_801056A8[arg0]++;
                } else if (D_80106620[arg0] < cnt - 3) {
                    D_80106620[arg0] = cnt - 3;
                }
            }
        }
    }
    if (D_801056E0 == -10) {
        func_800E5D74_ovl1(&o->unk254, D_80106450[arg0]);
    }
    return dist;
}
