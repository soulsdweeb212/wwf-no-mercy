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

#define gSPEndDisplayList(pkt) \
    { \
        Gfx *_g = (Gfx *)(pkt); \
        _g->w0 = 0xDF000000; \
        _g->w1 = 0; \
    }

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80001E08 */
void func_80001E08(f32 (*)[4], f32 (*)[4], f32 (*)[4]);
#endif
void func_80140918_ovl5(Image *);
Obj *func_80141D34_ovl5(s32, s32);
void func_80141E30_ovl5(Obj *, Obj *);
void func_80141E64_ovl5(Obj *, Obj *);
void func_80141E98_ovl5(f32 (*)[4], f32, f32, f32, f32, f32);
#ifdef TARGET_PC
/* PC: the definition's types; it builds the commands of the object's node. */
void func_80143EF0_ovl5(SceneNode *node, s32 width, s32 height, u8 *text);
#else
void func_80143EF0_ovl5(u8 *, s32, s32, s32);
#endif
extern f32 D_8016CA38[4][4];

#ifdef TARGET_PC
/* PC: a whole version: the object is a LayerObject (port_decls.h), its fields by name, and the text is a pointer. */
void func_8013AF70_ovl5(s32 layer, s32 index, s32 x, s32 y, s32 width, s32 height, u8 *text, s32 parent, s32 brother) {
    f32 m[4][4];
    Obj *object;
    Obj *relative;

    object = func_80141D34_ovl5(layer, index);
    if (object == NULL) {
        return;
    }
    if (parent != -1) {
        relative = func_80141D34_ovl5(layer, parent);
        if (relative == NULL) {
            return;
        }
        func_80141E30_ovl5(relative, object);
    } else if (brother != -1) {
        relative = func_80141D34_ovl5(layer, brother);
        if (relative == NULL) {
            return;
        }
        func_80141E64_ovl5(relative, object);
    }
    object->node.unk18 = 0x80;
    object->unk104 = 0;
    if (object->node.work != NULL) {
        object->node.work->unk24 = 0.0f;
    }
    gSPEndDisplayList(object->node.dl);
    object->node.unk19 = 1;
    object->x = x;
    object->y = y;
    object->angle = 0.0f;
    object->scaleX = 1.0f;
    object->scaleY = 1.0f;
    func_80141E98_ovl5(m, object->x, object->y, object->angle, object->scaleX, object->scaleY);
    func_80001E08(m, D_8016CA38, object->node.unk9C);
    func_80140918_ovl5(&object->picture);
    func_80143EF0_ovl5(&object->node, width, height, text);
}
#else
/* Object arg1 of layer arg0 at (arg2, arg3): child of object arg7, or next to object arg8. */
void func_8013AF70_ovl5(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8) {
    f32 m[4][4];
    Obj *p;
    Obj *q;

    p = func_80141D34_ovl5(arg0, arg1);
    if (p == NULL) {
        return;
    }
    if (arg7 != -1) {
        q = func_80141D34_ovl5(arg0, arg7);
        if (q == NULL) {
            return;
        }
        func_80141E30_ovl5(q, p);
    } else if (arg8 != -1) {
        q = func_80141D34_ovl5(arg0, arg8);
        if (q == NULL) {
            return;
        }
        func_80141E64_ovl5(q, p);
    }
    p->unk20 = 0x80;
    p->unk104 = 0;
    if (p->unk1C != NULL) {
        *(s32 *)(p->unk1C + 0x24) = 0;
    }
    gSPEndDisplayList(p->unk18);
    p->unk21 = 1;
    p->unkEC = arg2;
    p->unkF0 = arg3;
    p->unkF4 = 0.0f;
    p->unkF8 = 1.0f;
    p->unkFC = 1.0f;
    func_80141E98_ovl5(m, p->unkEC, p->unkF0, p->unkF4, p->unkF8, p->unkFC);
    func_80001E08(m, D_8016CA38, p->unkA4);
    func_80140918_ovl5(&p->unkE4);
    func_80143EF0_ovl5(p->unk8, arg4, arg5, arg6);
}
#endif
