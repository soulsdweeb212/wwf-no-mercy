#include "common.h"

typedef struct Vec3 { f32 x, y, z; } Vec3;
typedef struct E {
    char p0[8]; s32 a; s32 b; char p10[4]; s32 st; char p18[0x68];
    u16 f80; u16 f82; u16 f84; u16 f86; u16 f88; char p8A[0x14]; s16 id; char pA0[0x49];
    u8 fE9; char pEA[0x36]; Vec3 pos; char p12C[0x1B8]; SLOT_OF(u8) q; char p2E8[0x70];
} E;
typedef struct P {
    s32 v0; s32 v4; char p8[4]; s16 sC; s16 sE; char p10[2]; u8 b12; u8 b13; char p14[8];
    s32 v1C; char p20[4]; s32 v24; char p28[0x14]; s16 s3C; char p3E[2]; s16 s40; s16 s42; char p44[4];
    s32 v48; s16 s4C; s16 s4E; char p50[2]; s16 s52; s16 s54; char p56[2]; s32 v58; s16 s5C; char p5E[6];
    s32 v64; f32 f68; f32 f6C[4]; f32 f7C; u16 u80; u16 u82; char p84[4]; SLOT_OF(void) v88; SLOT_OF(void) v8C; f32 f90; char p94[0x1C];
} P;
typedef struct { char pad[0x40]; char f40[0x4D10 - 0x40]; } AA050;
typedef struct { char pad[0x88]; } B350;
extern E D_80159990[]; extern P D_801596C0[];
extern E *D_8016B8E8, *D_8016B8EC, *D_8016B92C, *D_80159618, *D_8016B71C, *D_8016B720;
extern P *D_8015A6F0;
extern u8 D_80159624, D_80159510, D_80162A78, D_8015A6F4, D_80159980, D_8016B590, D_8016B9E1, D_8016B93C, D_8016B9E0;
extern s8 D_8016B9CE;
extern Vec3 D_80159674, D_8016B9C0;
extern s32 D_80097EC0; extern s16 D_801452C4[], D_801452CC[]; extern void (*D_80145A10[])(void);
extern Vec3 D_8014D1A8[]; extern char D_801452AC[], D_80145298[];
extern AA050 D_800AA050[]; extern B350 D_8016B350[];
extern f64 D_8014EA30;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EA74 and func_8012EA9C */
f32 func_8012EA74(Vec3 *, Vec3 *); s32 func_8012EA9C(Vec3 *, Vec3 *); void func_8012E578(E *, f32 *); f32 func_8012E434(f32 *, Vec3 *);
#else
void func_8012E578(E *, f32 *);
f32 func_8012E434(f32 *, Vec3 *);
#endif
s16 func_8012EC28(Vec3 *); s16 func_800FD128(E *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800F0D04, func_800F0DA4 and func_800F0E78 */
s32 func_800FCBB0(E *, E *, s32); s32 func_800F0E78(s16, s32, s32, s32);
void func_800FD188(void); void func_800FCEB4(s32); void func_800FCF74(s32); void func_800FD040(char *); void func_800F0D04(s16); void func_800F0DA4(s16);
#else
s32 func_800FCBB0(E *, E *, s32);
void func_800FD188(void);
void func_800FCEB4(s32);
void func_800FCF74(s32);
void func_800FD040(char *);
#endif
void func_800F03F0(s8 n) {
    f32 tmp[8];
    s32 i;
    s16 *s1;
    s16 *s0;
    u8 *q;
    P *p;

    D_8016B8EC = D_80159990;
    D_8016B8E8 = &D_80159990[n];
    D_80159618 = &D_80159990[D_8016B8E8->a];
    D_8016B92C = &D_80159990[D_8016B8E8->b];
    D_8015A6F0 = p = &D_801596C0[n];
    D_8016B71C = &D_80159990[D_80159990[D_8016B8E8->b].a];
    D_8016B720 = &D_80159990[D_80159618->b];
    p->b12 = 0;
    p->sC = 0;
    p->sE = 0;
    D_8015A6F0->b13 = 0;
    D_8015A6F0->v88 = PTR_SLOT(D_800AA050[D_8016B8E8->id].f40);
    D_8015A6F0->v8C = PTR_SLOT(&D_8016B350[D_8016B8E8->id]);
    D_8015A6F0->f68 = func_8012EA74(&D_8016B8E8->pos, &D_80159618->pos);
    D_8015A6F0->v64 = func_8012EA9C(&D_8016B8E8->pos, &D_80159618->pos);
    D_8015A6F0->f90 = func_8012E0F0(D_8016B8E8->pos.y - D_80159618->pos.y);
    func_800FD188();
    D_8015A6F0->v24 = func_800FCBB0(D_8016B8E8, D_8016B8E8, D_8015A6F0->v24);
    D_8015A6F0->v48 = func_800FCBB0(D_80159618, D_8016B8E8, D_8015A6F0->v48);
    for (i = 0; i < 4; i++) {
        D_8015A6F0->f6C[i] = func_8012EA74(&D_8016B8E8->pos, &D_8014D1A8[i]);
    }
    func_8012E578(D_80159618, tmp);
    D_8015A6F0->f7C = func_8012E434(tmp, &D_8016B8E8->pos) + D_8014EA30;
    D_8015A6F0->s40 = func_800FD128(D_8016B8E8);
    D_8015A6F0->s52 = func_800FD128(D_80159618);
    D_8015A6F0->s42 = func_8012EC28(&D_8016B8E8->pos);
    D_8015A6F0->s54 = func_8012EC28(&D_80159618->pos);
    D_80159674 = D_8016B8E8->pos;
    D_8016B9C0 = D_80159618->pos;
    q = SLOT_PTR(u8, D_8016B8E8->q);
    D_80159624 = q[0x19];
    D_80159510 = q[0x1A];
    D_80162A78 = q[0x1E];
    D_8015A6F4 = q[0x1F];
    D_80159980 = q[0x22];
    D_8016B590 = q[0x23];
    D_8016B9E1 = q[0x24];
    D_8016B93C = q[0x25];
    D_8016B9E0 = q[0x26];
    D_8016B9CE = q[0x27];
    D_8016B8E8->f88 &= ~1;
    switch (D_80159618->st) {
    case 0x2E:
        if (!(D_8016B8E8->fE9 & 1) && (D_80159618->f80 & 8)) {
            D_8015A6F0->v48 = 0xF;
        }
        break;
    case 0x1B:
    case 0x1C:
        if (D_8015A6F0->v1C != 6 && D_8016B8E8->a != D_8016B8E8->b && (D_8015A6F0->u82 & 0x10B)
            && D_8015A6F0->s3C - D_8015A6F0->s4C >= -99 && D_8015A6F0->s3C >= 0x33
            && D_8015A6F0->s4C >= 0x1F && D_8015A6F0->s4E < 0x5A
            && func_800F0E78(D_80159618->id, 0x1B, 0x10, 0) < 3
            && func_800F0E78(D_80159618->id, 0x1C, 0x10, 0) < 3) {
            func_800FD040(D_8016B9CE == 2 ? D_80145298 : D_801452AC);
        }
        break;
    }
    switch (D_8016B8E8->st) {
    case 3:
        if (D_8016B8E8->f86 & 0x28) {
            D_8015A6F0->s5C = 0;
            break;
        }
    case 4:
        if (++D_8015A6F0->s5C > 0x96) {
            func_800FCEB4(0);
        }
        break;
    default:
        D_8015A6F0->s5C = 0;
        break;
    }
    switch (D_8015A6F0->v24) {
    case 6:
        func_800FCEB4(0x1D);
        break;
    case 3:
        func_800FCEB4(0x1E);
        break;
    case 7: case 15: case 20: case 38: case 40: case 59: case 60: case 61:
        func_800FCF74(0x1F);
        break;
    case 16: case 17: case 18:
        func_800FCF74(0x35);
        break;
    case 34:
        func_800FCF74(0x45);
        break;
    case 35:
        func_800FCF74(0x46);
        break;
    case 24:
        if (!(D_80097EC0 & 0x100000)) {
            func_800FCF74(0x36);
        }
        break;
    case 28:
        if (D_8015A6F0->v0 != 0x75) {
            func_800FCF74(0xF);
        }
        break;
    case 25:
        if (D_8015A6F0->v0 != 0x41 && D_8015A6F0->v0 != 0x42) {
            func_800FCEB4(0x41);
            D_8015A6F0->v4 = 4;
        }
        break;
    case 13:
        switch (D_8015A6F0->v0) {
        case 0x1A:
        case 0x66:
        case 0x67:
        case 0x6F:
        case 0x70:
        case 0x75:
        case 0x78:
            break;
        default:
            func_800FCF74(0x19);
            break;
        }
        break;
    }
    if (D_8015A6F0->v48 == 0x29) {
        func_800FCF74(0x73);
    }
    if (D_8016B8E8->st == 0xA5 && (D_8015A6F0->u82 & 1) && D_80159618->st == 0x31 && (D_80159618->f84 & 2)) {
        func_800FCF74(0x74);
    }
    if ((D_8016B8E8->fE9 & 0x10) && (D_8016B8E8->f82 & 2)) {
        if (++D_8015A6F0->v58 > 0x96) {
            D_8015A6F0->v58 = 0;
            func_800FCEB4(0);
        }
    } else {
        D_8015A6F0->v58 = 0;
    }
    func_800F0D04(D_8016B8E8->id);
    s1 = &D_801452C4[D_8016B8E8->id];
    s0 = &D_801452CC[D_8016B8E8->id];
    if (*s1 == D_8015A6F0->v0) {
        if (++*s0 > 299) {
            func_800FCF74(0);
            *s1 = D_8015A6F0->v0;
            *s0 = 0;
        }
    } else {
        *s1 = D_8015A6F0->v0;
        *s0 = 0;
    }
    func_800F0DA4(D_8016B8E8->id);
    D_80145A10[D_8015A6F0->v0]();
}
