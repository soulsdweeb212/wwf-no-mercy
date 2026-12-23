#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 3 uses 0x80150810 for a variable of its own; overlay 5's is D_80150810_ovl5. port.h defines Gfx, a
 * 16-byte command. */
#define D_80150810 D_80150810_ovl5
#else

typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

typedef struct {
    s16 x, y, z;
    s16 flag;
    s16 s, t;
    u8 r, g, b, a;
} Vtx;

#ifndef TARGET_PC /* on PC, port_decls.h defines LayerObject and LayerObjectPool (port.h's SpritePair, SceneNode) */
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
#endif

void bzero(void *, s32);
#ifdef TARGET_PC
/* PC: port_decls.h declares func_800007D4, func_800015B4 and func_80001E08; func_80001684's definition takes an s8. */
void func_80001684(void *object, s8 mode);
void func_8000161C(void *);
#else
void *func_800007D4(s32);
void func_800015B4(void *, s32, f32, f32, f32);
void func_80001684(void *, s32);
void func_8000161C(void *);
void func_80001E08(f32 (*)[4], f32 (*)[4], f32 (*)[4]);
#endif
void func_80035750(f32 (*)[4], f32, f32, f32, f32, f32, f32, f32);
void func_80035040(f32 (*)[4], f32, f32, f32, f32, f32, f32, f32, f32, f32);
void func_80142C60_ovl5(void);
void func_80145050_ovl5(void);
void func_801404F4_ovl5(void);
extern s32 D_80147AB0[0x50];
#ifdef TARGET_PC
/* PC: port_decls.h declares D_80150810_ovl5 and D_8016CA78; the layers' pointers hold LayerObjects. */
extern Gfx D_80162DE0[0x19][0xC8];
extern LayerObject *D_8016CA20;
extern LayerObject *D_8016CA24[2];
extern LayerObject *D_8016CA2C;
extern LayerObject *D_8016CA30;
#else
extern Objs D_80150810;
extern Gfx D_80162DE0[0x19][0xC8];
extern Obj *D_8016CA20;
extern Obj *D_8016CA24[2];
extern Obj *D_8016CA2C;
extern Obj *D_8016CA30;
#endif
extern u8 D_8016CA34;
extern f32 D_8016CA38[4][4];
#ifndef TARGET_PC /* on PC, port_decls.h declares D_8016CA78 */
extern Obj D_8016CA78;
#endif
extern void *D_8016CBB8[3];

#ifdef TARGET_PC
/* PC: the display list sizes in commands, for port.h's 16-byte Gfx (the N64 counts 8-byte commands in bytes). */
#define ROOT_DL_COMMANDS (0xA0 / 8)
#define LAYER1_DL_COMMANDS (0x370 / 8)
#define LAYER3_DL_COMMANDS (0x190 / 8)
#define LAYER3_VERTICES (0x80 / 0x10)

/* PC: a whole version. The objects are LayerObjects, reached by name in the pool D_80150810 (where D_8016CA20 and the
 * others point, as set below), each loop with an object pointer of its own, and cleared one by one by copying an
 * empty one: tools/port_data.py would read a bzero of these records at the PC's size from the N64's offsets, and
 * one pointer stepped through several layers as stepping from any of them. */
void func_801388E0_ovl5(void) {
    static const LayerObject emptyObject;
    f32 ortho[4][4];
    f32 look[4][4];
    s32 i;
    Gfx *dl;

    func_80142C60_ovl5();
    func_80145050_ovl5();
    func_800015B4(&D_8016CA78.node, -0x80, 0.0f, 0.0f, 0.0f);
    D_8016CA78.node.dl = func_800007D4(ROOT_DL_COMMANDS * sizeof(Gfx));
    func_80001684(&D_8016CA78.node, 0);
    func_8000161C(&D_8016CA78.node);
    func_801404F4_ovl5();
    D_8016CA20 = D_80150810.layer0;
    D_8016CA24[0] = D_80150810.layer1[0];
    D_8016CA24[1] = D_80150810.layer1[1];
    D_8016CA2C = D_80150810.layer2;
    D_8016CA30 = D_80150810.layer3;
    for (i = 0; i < 0x50; i++) {
        D_80150810.layer0[i] = emptyObject;
    }
    for (i = 0; i < 0x41; i++) {
        D_80150810.layer1[0][i] = emptyObject;
    }
    for (i = 0; i < 0x41; i++) {
        D_80150810.layer1[1][i] = emptyObject;
    }
    for (i = 0; i < 0x19; i++) {
        D_80150810.layer2[i] = emptyObject;
    }
    for (i = 0; i < 3; i++) {
        D_80150810.layer3[i] = emptyObject;
    }
    D_8016CA34 = 0;
    for (i = 0; i < 0x50; i++) {
        LayerObject *object = &D_80150810.layer0[i];

        func_800015B4(&object->node, -0x80, 0.0f, 0.0f, 0.0f);
        object->node.dl = func_800007D4(D_80147AB0[i] * sizeof(Gfx));
        func_80001684(&object->node, 0);
        func_8000161C(&object->node);
    }
    for (i = 0; i < 0x41; i++) {
        LayerObject *object = &D_80150810.layer1[0][i];

        func_800015B4(&object->node, -0x80, 0.0f, 0.0f, 0.0f);
        object->node.dl = func_800007D4(LAYER1_DL_COMMANDS * sizeof(Gfx));
        func_80001684(&object->node, 0);
        func_8000161C(&object->node);
    }
    for (i = 0; i < 0x41; i++) {
        LayerObject *object = &D_80150810.layer1[1][i];

        func_800015B4(&object->node, -0x80, 0.0f, 0.0f, 0.0f);
        object->node.dl = func_800007D4(LAYER1_DL_COMMANDS * sizeof(Gfx));
        func_80001684(&object->node, 0);
        func_8000161C(&object->node);
    }
    for (i = 0, dl = D_80162DE0[0]; i < 0x19; i++) {
        LayerObject *object = &D_80150810.layer2[i];

        func_800015B4(&object->node, -0x80, 0.0f, 0.0f, 0.0f);
        object->node.dl = dl;
        dl += 0xC8;
        func_80001684(&object->node, 0);
        func_8000161C(&object->node);
    }
    for (i = 0; i < 3; i++) {
        LayerObject *object = &D_80150810.layer3[i];

        func_800015B4(&object->node, -0x80, 0.0f, 0.0f, 0.0f);
        object->node.dl = func_800007D4(LAYER3_DL_COMMANDS * sizeof(Gfx));
        func_80001684(&object->node, 0);
        func_8000161C(&object->node);
        object->node.unk1B = LAYER3_VERTICES;
        object->node.vtx = func_800007D4(LAYER3_VERTICES * sizeof(Vtx));
        D_8016CBB8[i] = func_800007D4(0x1210);
    }
    func_80035750(ortho, 0.0f, 320.0f, 0.0f, 240.0f, -1.0f, 10.0f, 1.0f);
    func_80035040(look, 0.0f, 240.0f, -1.0f, 0.0f, 240.0f, 0.0f, 0.0f, -1.0f, 0.0f);
    func_80001E08(look, ortho, D_8016CA38);
}
#else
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
#endif
