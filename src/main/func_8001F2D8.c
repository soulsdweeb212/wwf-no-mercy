#include "common.h"

#ifdef TARGET_PC
/* PC: the records are port.h's SceneNode and WorkBlock, whose fields have other names than here. */
typedef SceneNode Obj;
#define f0 parent
#define f8 next
#define f14 work
#define f18 unk18
#define mtx local
#define f24 unk24
#else
typedef struct Sub { u8 p[0x24]; f32 f24; } Sub;
typedef struct Obj { void *f0; u8 p4[4]; s32 f8; u8 pc[8]; Sub *f14; u8 f18; u8 p19[3]; f32 mtx[0x30]; } Obj;
#endif
#ifdef TARGET_PC
/* PC: the records are port.h's ModelPart, which is larger than on the N64. */
typedef ModelPart S34;
#else
typedef struct S34 { u8 p[0x34]; } S34;
#endif
typedef struct V3 { f32 x, y, z; } V3;
typedef struct Vec { f32 x, y, z, w; } Vec;
extern s16 D_80083FDE, D_80083FDC, D_80083FE0, D_80083FE2, D_80052334[];
extern V3 D_80083FE8;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_8007D88C and D_8007E944 */
extern s32 D_80083FD8, D_8007D88C, D_8007E944, D_800A9950;
#else
extern s32 D_80083FD8, D_800A9950;
#endif
extern u8 D_80097FD8;
extern void *D_80052280[], *D_800522BC[], *D_80052354[], *D_800526C0[], *D_80052758[];
#ifdef TARGET_PC
/* PC: the first two tables' entries are addresses, s32 on the N64. */
extern void *D_800522F8[], *D_80052390[];
extern s32 D_800527EC[];
#else
extern s32 D_800522F8[], D_80052390[], D_800527EC[];
#endif
extern s16 D_800523CC[];
extern V3 D_800523EC[];
extern V3 D_80051C7C[], D_800525D0[];
#ifdef TARGET_PC
/* PC: the rows' entries are addresses, s32 on the N64. */
extern void **D_800526FC[], **D_80052790[];
#else
extern s32 *D_800526FC[], *D_80052790[];
#endif
extern u16 D_80052738[], D_800527CC[], D_80052518[], D_800525B0[];
extern s16 *D_800524A0[], *D_80052538[];
extern u16 *D_800524DC[], *D_80052574[];
extern s32 D_80052684[];
#ifndef TARGET_PC /* on PC, port_decls.h declares D_800837B8 and D_80083C58 */
extern s32 D_8007D890[], D_8007E948[], D_800837B8[], D_80083C58[];
#else
extern ModelPart D_8007D890[78], D_8007E948[15];
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares these arrays and single records */
extern S34 D_80083800[], D_80083C98[], D_800820D0[], D_80083500[];
extern Obj D_8007D7B0, D_8007E868, D_800836D8, D_80083B78, D_8007EC60[], D_80082D40[];
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800015B4 */
void func_800015B4(void *, s32, f32, f32, f32);
#endif
void func_8000161C(void *);
void func_80001684(void *, s32);
void func_80002268(void *);
void func_8000C548(void *, void *, s8, f32, f32, f32);
void func_80010FD4(void *, f32);
void func_80038A00(void *, f32, f32, f32);
void func_80038900(void *, void *, void *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80010314 */
s32 func_80010314(void *, void *, s32, s16);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8001062C */
void func_8001062C(void *, void *, s32, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80038AC0 */
void func_80038AC0(void *, f32, f32, f32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000C58C */
void func_8000C58C(void *, void *, s32, s16, s32, s32, void *);
#endif
void func_8000CA18(void *, s16, s16);

void func_8001F2D8(s16 id, f32 scale, Vec *pos) {
    f32 m20[16], m60[16], mA0[16];
    s32 flag;
    u16 i;
    Obj *p;
    S34 *q;

    D_80083FE8.x = pos->x;
    D_80083FE8.y = pos->y;
    D_80083FE8.z = pos->z;
    D_80083FDE = id;
    D_80083FD8 = 0;
    D_80083FDC = 0;
    D_80083FE0 = 0;
    D_80083FE2 = 0;
    func_80010FD4(m20, pos->w);
    func_80038A00(m60, scale, scale, scale);
    func_80038900(m20, m60, mA0);
    p = &D_8007D7B0;
    if (D_800A9950 & 0x200000) D_8007D88C = func_80010314(D_8007D890, D_800522BC[D_80083FDE], D_800522F8[D_80083FDE], D_80052334[D_80083FDE]);
    else D_8007D88C = func_80010314(D_8007D890, D_80052280[D_80083FDE], D_800522F8[D_80083FDE], D_80052334[D_80083FDE]);
    func_800015B4(p, 0, pos->x, pos->y, pos->z);
    func_80038900(mA0, p->mtx, p->mtx);
    func_8001062C(p, D_8007D890, D_8007D88C, 0);
    func_8000161C(p);
    p->f8 = 0;
    p->f14->f24 = 1000.0f;
    p = &D_8007E868;
    func_800015B4(p, 0, 0.0f, 0.0f, 0.0f);
    if (D_80052354[D_80083FDE]) {
        D_8007E944 = func_80010314(D_8007E948, D_80052354[D_80083FDE], D_80052390[D_80083FDE], D_800523CC[D_80083FDE]);
        func_80038AC0(p->mtx, D_800523EC[D_80083FDE].x, D_800523EC[D_80083FDE].y, D_800523EC[D_80083FDE].z);
        func_8001062C(p, D_8007E948, D_8007E944, 0);
    } else {
        func_80001684(p, 0);
        p->f18 = 0x80;
    }
    func_8000161C(p);
    p->f0 = &D_8007D7B0;
    p->f8 = 0;
    p->f14->f24 = 500.0f;
    p = &D_800836D8;
    func_800015B4(p, 0, 0.0f, 0.0f, 0.0f);
    if (D_80052738[D_80083FDE]) {
        for (i = 0; i < D_80052738[D_80083FDE]; i++)
            D_800837B8[i] = func_80010314(&D_80083800[i], D_800526C0[D_80083FDE], D_800526FC[D_80083FDE][i], 1);
        func_80038AC0(p->mtx, pos->x, pos->y, pos->z);
        func_80038900(mA0, p->mtx, p->mtx);
        func_8001062C(p, D_80083800, D_800837B8[0], 0);
    } else {
        func_80001684(p, 0);
        p->f18 = 0x80;
    }
    func_8000161C(p);
    p->f8 = 0;
    p->f14->f24 = (f32)(u32)D_800527EC[D_80083FDE];
    p = &D_80083B78;
    func_800015B4(p, 0, 0.0f, 0.0f, 0.0f);
    if (D_800527CC[D_80083FDE]) {
        for (i = 0; i < D_800527CC[D_80083FDE]; i++)
            D_80083C58[i] = func_80010314(&D_80083C98[i], D_80052758[D_80083FDE], D_80052790[D_80083FDE][i], 1);
        func_80038AC0(p->mtx, pos->x, pos->y, pos->z);
        func_80038900(mA0, p->mtx, p->mtx);
        func_8001062C(p, D_80083C98, D_80083C58[0], 0);
    } else {
        func_80001684(p, 0);
        p->f18 = 0x80;
    }
    func_8000161C(p);
    p->f8 = 0;
    p->f14->f24 = (f32)(u32)D_800527EC[D_80083FDE];
    p = D_8007EC60;
    q = D_800820D0;
    flag = (D_80097FD8 == 1) * 4;
    for (i = 0; i < 0x3D; i++, p++, q++) {
        func_8000C548(p, q, flag, pos->x, pos->y, pos->z);
        if (i < D_80052518[D_80083FDE]) {
            func_8000C58C(p, q, 0, D_800524A0[D_80083FDE][i], 0, 0, p + 1);
            func_80038900(mA0, p->mtx, p->mtx);
            func_8000CA18(q, D_800524DC[D_80083FDE][i] + 1, D_800524DC[D_80083FDE][i]);
        } else {
            func_80001684(p, 0);
            func_8000161C(p);
            p->f18 = 0x80;
        }
        p->f14->f24 = 20.0f;
        if (i == D_80052518[D_80083FDE] - 1) p->f8 = 0;
    }
    p = D_80082D40;
    q = D_80083500;
    func_80010FD4(m20, (f32)D_80052684[D_80083FDE]);
    func_80038900(m20, m60, mA0);
    for (i = 0; i < 9; i++, p++, q++) {
        if (i < D_800525B0[D_80083FDE]) {
            switch (D_80083FDE + 10) {
            case 21:
                func_8000C548(p, q, flag, pos->x + D_80051C7C[i].x, pos->y + D_80051C7C[i].y, pos->z + D_80051C7C[i].z);
                func_8000C58C(p, q, 0, D_80052538[D_80083FDE][i], 0, 0, p + 1);
                func_80038900(mA0, p->mtx, p->mtx);
                func_8000CA18(q, D_80052574[D_80083FDE][i] + 1, D_80052574[D_80083FDE][i]);
                p->f14->f24 = 75.0f;
                break;
            case 24:
                func_8000C548(p, q, flag, pos->x + D_800525D0[D_80083FDE].x, pos->y + D_800525D0[D_80083FDE].y, pos->z + D_800525D0[D_80083FDE].z);
                func_8000C58C(p, q, 0, D_80052538[D_80083FDE][i], 0, 0, p + 1);
                func_80038900(mA0, p->mtx, p->mtx);
                func_8000CA18(q, D_80052574[D_80083FDE][i] + 1, D_80052574[D_80083FDE][i]);
                if (i == 0 || i == 3) p->f14->f24 = 60.0f;
                else p->f14->f24 = 80.0f;
                break;
            default:
                func_8000C548(p, q, flag, pos->x, pos->y, pos->z);
                func_8000C58C(p, q, 0, D_80052538[D_80083FDE][i], 0, 0, p + 1);
                func_80038900(mA0, p->mtx, p->mtx);
                func_8000CA18(q, D_80052574[D_80083FDE][i] + 1, D_80052574[D_80083FDE][i]);
                break;
            }
        } else {
            func_8000C548(p, q, 0, 0.0f, 0.0f, 0.0f);
            func_80001684(p, 0);
            func_8000161C(p);
            p->f18 = 0x80;
        }
        if (i == D_800525B0[D_80083FDE] - 1) p->f8 = 0;
    }
    func_80002268(&D_8007D7B0);
    if (D_80052354[D_80083FDE]) func_80002268(&D_8007E868);
    if (D_80052738[D_80083FDE]) func_80002268(&D_800836D8);
    if (D_800527CC[D_80083FDE]) func_80002268(&D_80083B78);
    func_80002268(D_8007EC60);
    if (D_800525B0[D_80083FDE]) func_80002268(D_80082D40);
}
