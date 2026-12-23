#include "common.h"

typedef struct {
    u8 pad0[0x254];
    f32 unk254;
    f32 unk258;
    f32 unk25C;
    s32 unk260;
    s16 unk264;
    s16 unk266;
    u16 unk268;
    s16 unk26A;
    s16 unk26C;
    u16 unk26E;
    u8 pad270[0x82];
    s16 unk2F2;
    s16 unk2F4;
    s16 unk2F6;
    s16 unk2F8;
    s16 unk2FA;
    s16 unk2FC;
#ifdef TARGET_PC
    /* PC: +0x300 is a 16-bit value whose low byte the N64 reads at +0x301 (overlay 2 writes the whole s16). In the PC's
     * byte order that byte is the first one, so the PC names the s16 and takes its low byte (see the pose call). */
    u8 pad2FE[2];
    s16 unk300;
#else
    u8 pad2FE[3];
    s8 unk301;
#endif
    u8 pad302[2];
    u16 unk304;
    s32 unk308;
    s16 unk30C;
    s16 unk30E;
    u8 unk310;
    u8 unk311;
    s16 unk312;
    s16 unk314;
    s16 unk316;
} Ent;

typedef struct {
    u8 pad0[0x1810];
} S80091CC0;

#ifdef TARGET_PC
/* PC: port_decls.h declares func_80011A54, func_80012130 and D_80091CC0 (the scene nodes of the four wrestlers, a row
 * of 28 SceneNode each). func_80001AA4 takes the address of the row as void * and the light's direction as f32 *, as
 * its definition does. */
void func_80001AA4(void *, f32 *, u8, u8);
#else
void func_80001AA4(S80091CC0 *, s32 *, u8, u8);
s16 func_80011A54(s16);
void func_80012130(s16, s16, s16, f32 *, s32, s32, s32, s32);
#endif
void func_80014494(s16, f32, f32);
void func_80014E44(s16, s32);
void func_80014F5C(s16);
f32 func_80034EF0(f32);
f32 func_80036460(f32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800E2784_ovl1, func_800E609C_ovl1 and D_80091CC0 */
void func_800E2784_ovl1(s32 *, f32, f32, f32);
s16 func_800E609C_ovl1(Ent *, s16);
extern S80091CC0 D_80091CC0[];
#endif
#ifdef TARGET_PC
/* PC: overlay 5 writes four s32s from D_801056E0 (its scene's unk4C0, func_80107200_ovl5), so D_801056E0 is one
 * object of 0x10 bytes and D_801056E8 the byte at +8; no code reads that s32 whole (pc_rules 3.8). */
extern s32 D_801056E0[4];
#define D_801056E8 (((u8 *)D_801056E0)[8])
#else
extern s32 D_801056E0;
extern u8 D_801056E8;
#endif
extern Ent *D_80106128;
#ifdef TARGET_PC
/* PC: three floats, the light's direction, which func_800E2784_ovl1 sets and func_80001AA4 reads as f32. */
extern f32 D_8010649C[];
#else
extern s32 D_8010649C[];
#endif
extern u8 D_80106680;

/* func_800E6274_ovl1 - name: animateMenuWrestler(index, angle)
 *
 * One frame of menu wrestler index: unless +0x308 is 0x80, picks his animation (+0x2F4 = lookResource(+0x2F2)),
 * poses his model at frame +0x2F6 (func_80012130 with his place at +0x254), sets the camera height by D_801056E0
 * (func_80014494), advances the frame, and when +0x30C is set, sets the light for his scene nodes (func_80001AA4 on
 * D_80091CC0[index]) from the angle (low byte of angle) or from +0x312..+0x316.
 *
 * Worth knowing:
 *   - The meanings of D_801056E0's values (-3, -4, -6) and of func_80014494's numbers are inferred to be screen
 *     modes and camera heights.
 *   - Each frame it first hands func_80014E44 the 16 bits at +0x30A, the low half of the s32 state at +0x308, as the
 *     draw group of his scene nodes: 0x80 keeps a wrestler who is not in the scene hidden, 4 shows him.
 *   - The pose flags it gives func_80012130 are the byte at +0x301, the low byte of the 16-bit value at +0x300 that
 *     overlay 2 writes (2: ease into a new animation, inferred).
 */
void func_800E6274_ovl1(s32 arg0, s32 arg1) {
    Ent *p = &D_80106128[arg0];
    f32 y;
    f32 a;

    p->unk260 &= 0xFFF;
#ifdef TARGET_PC
    /* PC: the N64 reads the 16 bits at +0x30A, the low half of the s32 unk308 in its byte order (lhu), and hands them
     * to func_80014E44 as the draw group of this wrestler's scene nodes (0x80: hidden). On the PC those bytes are the
     * high half, always 0, so the PC passes the low half by value. */
    u16 drawGroup = (u16)p->unk308;
    func_80014E44(arg0, drawGroup);
#else
    func_80014E44(arg0, *(u16 *)((u8 *)p + 0x30A));
#endif
    if (p->unk308 == 0x80) {
        return;
    }
    p->unk2F4 = func_800E609C_ovl1(p, p->unk2F2);
    p->unk2FA = func_80011A54(p->unk2F4);
    if (p->unk2FA < p->unk2F6) {
        p->unk2F6 = 0;
        p->unk2F8 = 0;
    }
#ifdef TARGET_PC
    /* PC: unk254 to unk260 are the wrestler's place (x, y, z and an angle), the record that func_80012130 reads as
     * its struct Place_80012130 (port_decls.h). The pose flags are the low byte of unk300, which the N64 reads at
     * +0x301 (lb). */
    s8 poseFlags = (s8)p->unk300;
    func_80012130(arg0, p->unk2F4, p->unk2F6, (struct Place_80012130 *)&p->unk254, 0, poseFlags, 0, 0);
#else
    func_80012130(arg0, p->unk2F4, p->unk2F6, &p->unk254, 0, p->unk301, 0, 0);
#endif
    if (p->unk308 == 4) {
        func_80014F5C(arg0);
        if (p->unk25C > 550.0f) {
            func_80014494(arg0, 90.0f, p->unk258);
        } else {
            func_80014494(arg0, 90.0f, 0.0f);
        }
    } else {
#ifdef TARGET_PC
        /* PC: D_801056E0's first s32 (above). */
        if (D_801056E0[0] == -4 || D_801056E0[0] == -3) {
#else
        if (D_801056E0 == -4 || D_801056E0 == -3) {
#endif
            y = 0.0f;
            func_80014494(arg0, y, y);
#ifdef TARGET_PC
        /* PC: as above. */
        } else if (D_801056E0[0] == -6) {
#else
        } else if (D_801056E0 == -6) {
#endif
            func_80014494(arg0, p->unk258, p->unk258);
        } else {
            y = -1000.0f;
            func_80014494(arg0, y, y);
        }
    }
    p->unk2F8 = ++p->unk2F6;
    if (p->unk30C != 0) {
        if (!(p->unk26A & 0x8000)) {
            a = (arg1 & 0xFF) * 0.024543671875;
            func_80034EF0(a);
            func_80036460(a);
            func_800E2784_ovl1(D_8010649C, 250.0f, 1000.0f, -1000.0f);
            D_801056E8 = 0xFF;
            D_80106680 = 0x80;
        } else {
            func_800E2784_ovl1(D_8010649C, p->unk312, p->unk314, p->unk316);
            D_801056E8 = p->unk310;
            D_80106680 = p->unk311;
        }
        func_80001AA4(&D_80091CC0[arg0], D_8010649C, D_801056E8, D_80106680);
        p->unk30C = 0;
    }
}
