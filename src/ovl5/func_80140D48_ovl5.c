#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx, a 16-byte command */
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

#ifdef TARGET_PC
/* PC: the objects are port_decls.h's LayerObjects, and their pictures port.h's SpritePairs. */
typedef SpritePair Image;
typedef LayerObject Obj;
#else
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
#endif

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80001E08 */
void func_80001E08(f32 (*)[4], f32 (*)[4], f32 (*)[4]);
#endif
void func_80141E98_ovl5(f32 (*)[4], f32, f32, f32, f32, f32);
void func_8014216C_ovl5(Obj *);
void func_801421D8_ovl5(Obj *);
void func_801422D8_ovl5(Obj *);
void func_8014241C_ovl5(Obj *);
void func_801424D4_ovl5(Obj *);
void func_801425D4_ovl5(Obj *);
void func_80142770_ovl5(Obj *);
void func_80142834_ovl5(Obj *);
void func_8014292C_ovl5(Obj *);
void func_80142A10_ovl5(Obj *);
void func_80142B08_ovl5(Obj *);
void func_80142BE8_ovl5(Obj *);
extern f32 D_8016CA38[4][4];

/* Runs the effects of one object and makes its matrix. */
void func_80140D48_ovl5(Obj *arg0) {
    f32 m[4][4];
    s32 flags;

    if (arg0->unk138 != 0) {
        arg0->unk138--;
        return;
    }
#ifdef TARGET_PC
    /* PC: the object is a LayerObject; its node's +0x18 is the N64's +0x20. */
    if (arg0->node.unk18 == 0x80) {
        return;
    }
#else
    if (arg0->unk20 == 0x80) {
        return;
    }
#endif
    flags = arg0->unk104;
    if (flags == 0) {
        return;
    }
    if (flags & 1) {
        func_801421D8_ovl5(arg0);
    }
    if (flags & 2) {
        func_8014216C_ovl5(arg0);
    }
    if (flags & 8) {
        func_801422D8_ovl5(arg0);
    }
    if (flags & 4) {
        func_801422D8_ovl5(arg0);
    }
    if (flags & 0x10) {
        func_8014241C_ovl5(arg0);
    }
    if (flags & 0x20) {
        func_801424D4_ovl5(arg0);
    }
    if (flags & 0x40) {
        func_801425D4_ovl5(arg0);
    }
    if (flags & 0x80) {
        func_80142770_ovl5(arg0);
    }
    if (flags & 0x200) {
        func_80142834_ovl5(arg0);
    }
    if (flags & 0x400) {
        func_8014292C_ovl5(arg0);
    }
    if (flags & 0x800) {
        func_80142A10_ovl5(arg0);
    }
    if (flags & 0x1000) {
        func_80142B08_ovl5(arg0);
    }
    if (flags & 0x2000) {
        func_80142BE8_ovl5(arg0);
    }
#ifdef TARGET_PC
    /* PC: LayerObject's fields by name. */
    func_80141E98_ovl5(m, arg0->x, arg0->y, arg0->angle, arg0->scaleX, arg0->scaleY);
    func_80001E08(m, D_8016CA38, arg0->node.unk9C);
#else
    func_80141E98_ovl5(m, arg0->unkEC, arg0->unkF0, arg0->unkF4, arg0->unkF8, arg0->unkFC);
    func_80001E08(m, D_8016CA38, arg0->unkA4);
#endif
}
