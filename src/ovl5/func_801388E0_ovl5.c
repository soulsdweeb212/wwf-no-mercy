#include "common.h"

typedef struct {
    u32 w0;
    u32 w1;
} Gfx;

typedef struct {
    s16 x, y, z;
    s16 flag;
    s16 s, t;
    u8 r, g, b, a;
} Vtx;

typedef struct {
    s32 unk0;
    s32 unk4;
} Image;

/* A 2D object (0x13C bytes) of the menus' scene. */
typedef struct Obj {
    struct Obj *unk0;
    struct Obj *unk4;
    u8 unk8[0xC];
    Vtx *unk14;
    Gfx *unk18;
    u8 *unk1C;
    u8 unk20;
    u8 unk21;
    u8 unk22;
    s8 unk23;
    u8 pad24[0x80];
    f32 unkA4[4][4];
    Image unkE4;
    f32 unkEC;
    f32 unkF0;
    f32 unkF4;
    f32 unkF8;
    f32 unkFC;
    f32 unk100;
    s32 unk104;
    u8 pad108[0x30];
    u8 unk138;
    u8 pad139[3];
} Obj;

typedef struct {
    Obj unk0[0x50];
    Obj unk62C0[2][0x41];
    Obj unk10338[0x19];
    Obj unk12214[3];
} Objs;

void bzero(void *, s32);
void *func_800007D4(s32);
void func_800015B4(void *, s32, f32, f32, f32);
void func_80001684(void *, s32);
void func_8000161C(void *);
void func_80001E08(f32 (*)[4], f32 (*)[4], f32 (*)[4]);
void func_80035750(f32 (*)[4], f32, f32, f32, f32, f32, f32, f32);
void func_80035040(f32 (*)[4], f32, f32, f32, f32, f32, f32, f32, f32, f32);
void func_80142C60_ovl5(void);
void func_80145050_ovl5(void);
void func_801404F4_ovl5(void);
extern s32 D_80147AB0[0x50];
extern Objs D_80150810;
extern Gfx D_80162DE0[0x19][0xC8];
extern Obj *D_8016CA20;
extern Obj *D_8016CA24[2];
extern Obj *D_8016CA2C;
extern Obj *D_8016CA30;
extern u8 D_8016CA34;
extern f32 D_8016CA38[4][4];
extern Obj D_8016CA78;
extern void *D_8016CBB8[3];

void func_801388E0_ovl5(void) {
    f32 ortho[4][4];
    f32 look[4][4];
    s32 i;
    Obj *p;
    Gfx *dl;

    func_80142C60_ovl5();
    func_80145050_ovl5();
    func_800015B4(D_8016CA78.unk8, -0x80, 0.0f, 0.0f, 0.0f);
    D_8016CA78.unk18 = func_800007D4(0xA0);
    func_80001684(D_8016CA78.unk8, 0);
    func_8000161C(D_8016CA78.unk8);
    func_801404F4_ovl5();
    D_8016CA20 = D_80150810.unk0;
    D_8016CA24[0] = D_80150810.unk62C0[0];
    D_8016CA24[1] = D_80150810.unk62C0[1];
    D_8016CA2C = D_80150810.unk10338;
    D_8016CA30 = D_80150810.unk12214;
    bzero(D_8016CA20, sizeof(D_80150810.unk0));
    bzero(D_8016CA24[0], sizeof(D_80150810.unk62C0[0]));
    bzero(D_8016CA24[1], sizeof(D_80150810.unk62C0[1]));
    bzero(D_8016CA2C, sizeof(D_80150810.unk10338));
    bzero(D_8016CA30, sizeof(D_80150810.unk12214));
    D_8016CA34 = 0;
    for (p = D_8016CA20, i = 0; i < 0x50; i++, p++) {
        func_800015B4(p->unk8, -0x80, 0.0f, 0.0f, 0.0f);
        p->unk18 = func_800007D4(D_80147AB0[i] * 8);
        func_80001684(p->unk8, 0);
        func_8000161C(p->unk8);
    }
    for (p = D_8016CA24[0], i = 0; i < 0x41; i++, p++) {
        func_800015B4(p->unk8, -0x80, 0.0f, 0.0f, 0.0f);
        p->unk18 = func_800007D4(0x370);
        func_80001684(p->unk8, 0);
        func_8000161C(p->unk8);
    }
    for (p = D_8016CA24[1], i = 0; i < 0x41; i++, p++) {
        func_800015B4(p->unk8, -0x80, 0.0f, 0.0f, 0.0f);
        p->unk18 = func_800007D4(0x370);
        func_80001684(p->unk8, 0);
        func_8000161C(p->unk8);
    }
    for (p = D_8016CA2C, i = 0, dl = D_80162DE0[0]; i < 0x19; i++, p++) {
        func_800015B4(p->unk8, -0x80, 0.0f, 0.0f, 0.0f);
        p->unk18 = dl;
        dl += 0xC8;
        func_80001684(p->unk8, 0);
        func_8000161C(p->unk8);
    }
    for (p = D_8016CA30, i = 0; i < 3; p++, i++) {
        func_800015B4(p->unk8, -0x80, 0.0f, 0.0f, 0.0f);
        p->unk18 = func_800007D4(0x190);
        func_80001684(p->unk8, 0);
        func_8000161C(p->unk8);
        p->unk23 = 8;
        p->unk14 = func_800007D4(0x80);
        D_8016CBB8[i] = func_800007D4(0x1210);
    }
    func_80035750(ortho, 0.0f, 320.0f, 0.0f, 240.0f, -1.0f, 10.0f, 1.0f);
    func_80035040(look, 0.0f, 240.0f, -1.0f, 0.0f, 240.0f, 0.0f, 0.0f, -1.0f, 0.0f);
    func_80001E08(look, ortho, D_8016CA38);
}
