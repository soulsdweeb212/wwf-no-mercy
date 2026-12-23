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
    u8 *file;
    u16 *palette;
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
    f32 unk108;
    f32 unk10C;
    f32 unk110;
    f32 unk114;
    f32 unk118;
    f32 unk11C;
    f32 unk120;
    f32 unk124;
    f32 unk128;
    f32 unk12C;
    s32 unk130;
    s16 unk134;
    s16 unk136;
    u8 unk138;
    u8 pad139[3];
} Obj;
#endif

typedef struct {
    u32 n;
    f32 x;
    f32 y;
} Arg;

typedef struct {
    f32 v[4];
} Shade;

#define GW(pkt, a, b) \
    { \
        Gfx *_g = (Gfx *)(pkt); \
        _g->w0 = (u32)(a); \
        _g->w1 = (u32)(b); \
    }
#define gSPEndDisplayList(pkt) GW(pkt, 0xDF000000, 0)

void func_8000093C(void *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000F944 and func_80001E08 */
void func_8000F944(Image *, s16, s16);
void func_80001E08(f32 (*)[4], f32 (*)[4], f32 (*)[4]);
#endif
void func_80141E98_ovl5(f32 (*)[4], f32, f32, f32, f32, f32);
void func_80140918_ovl5(Image *);
void func_801407C0_ovl5(Image *);
void func_80142098_ovl5(Image *);
extern f32 D_8016CA38[4][4];
extern Shade D_8014DDDC;

#define SET_MATRIX(p) \
    func_80141E98_ovl5(m, p->unkEC, p->unkF0, p->unkF4, p->unkF8, p->unkFC); \
    func_80001E08(m, D_8016CA38, p->unkA4)

#ifdef TARGET_PC
static void set_object_matrix(LayerObject *object) {
    f32 m[4][4];

    func_80141E98_ovl5(m, object->x, object->y, object->angle, object->scaleX, object->scaleY);
    func_80001E08(m, D_8016CA38, object->node.unk9C);
}

static u8 clamp_colour(s16 value) {
    if (value < 0) {
        return 0;
    }
    if (value > 255) {
        return 255;
    }
    return value;
}

/* PC: a whole version: the values are as wide as a pointer (port_decls.h). The operations that read a number read
 * the low 32 bits, which is what the N64 passes; those that read an address cast it back. */
s32 func_80141034_ovl5(LayerObject *object, s32 op, intptr_t value1, intptr_t value2) {
    Shade shade = D_8014DDDC;
    f32 scale;
    s32 number1 = (s32)value1;
    s32 number2 = (s32)value2;
    f32 *first;
    f32 *second;
    Arg *move;
    s32 i;
    s32 j;
    Vtx *v;
    u16 *colours;
    u32 colour;
    Gfx *dl;

    switch (op) {
    case 0:
        if (number1 & 0x8000) {
            number1 &= ~8;
            func_80141034_ovl5(object, 7, 0xFF, 0);
        }
        object->node.unk18 = number1;
        if (object->node.work != NULL) {
            object->node.work->unk24 = number2;
        }
        break;
    case 1:
        if (number1 & 0x8000) {
            number1 &= ~8;
            func_80141034_ovl5(object, 7, 0xFF, 0);
        }
        object->node.unk18 = number1;
        break;
    case 0xA:
        if (object->node.work != NULL) {
            object->node.work->unk24 = number1;
        }
        break;
    case 0x26:
        object->child = NULL;
        object->next = NULL;
        break;
    case 2:
        object->x = number1;
        object->y = number2;
        set_object_matrix(object);
        object->unk104 &= ~1;
        break;
    case 3:
        first = (f32 *)value1;
        second = (f32 *)value2;
        object->x = *first;
        object->y = *second;
        set_object_matrix(object);
        object->unk104 &= ~1;
        break;
    case 4:
        object->x += number1;
        object->y += number2;
        set_object_matrix(object);
        object->unk104 &= ~1;
        break;
    case 0x20:
        first = (f32 *)value1;
        second = (f32 *)value2;
        *first = object->x;
        *second = object->y;
        break;
    case 5:
        object->angle = number1 * (3.141593f / 180.0f);
        set_object_matrix(object);
        break;
    case 6:
        first = (f32 *)value1;
        second = (f32 *)value2;
        object->scaleX = *first;
        object->scaleY = *second;
        set_object_matrix(object);
        object->unk104 &= ~0x20;
        break;
    case 7:
        v = object->node.vtx;
        for (i = 0; i < object->node.unk1B; i++, v++) {
            v->a = number1;
        }
        break;
    case 8:
        v = object->node.vtx;
        for (i = 0; i < object->node.unk1B; i++, v++) {
            v->r = (number1 & 0xFF0000) >> 16;
            v->g = (number1 & 0xFF00) >> 8;
            v->b = number1 & 0xFF;
        }
        break;
    case 9:
        v = object->node.vtx;
        for (i = 0; i < object->node.unk1B; i++, v++) {
            v->r = (number1 & 0xFF0000) >> 16;
            v->g = (number1 & 0xFF00) >> 8;
            v->b = number1 & 0xFF;
            v->a = (number1 & 0xFF000000) >> 24;
        }
        break;
    case 0xB:
        move = (Arg *)value1;
        object->unk108[LAYER_TOX] = move->x;
        object->unk108[LAYER_TOY] = move->y;
        object->unk108[LAYER_DX] = (object->unk108[LAYER_TOX] - object->x) / move->n;
        object->unk108[LAYER_DY] = (object->unk108[LAYER_TOY] - object->y) / move->n;
        object->unk104 |= 1;
        break;
    case 0xC:
        move = (Arg *)value1;
        object->unk108[LAYER_TOX] = object->x + move->x;
        object->unk108[LAYER_TOY] = object->y + move->y;
        object->unk108[LAYER_DX] = (object->unk108[LAYER_TOX] - object->x) / move->n;
        object->unk108[LAYER_DY] = (object->unk108[LAYER_TOY] - object->y) / move->n;
        object->unk104 |= 1;
        break;
    case 0xD:
        object->unk108[LAYER_DANGLE] = 6.2831855f / number1;
        object->unk104 |= 2;
        break;
    case 0xE:
        move = (Arg *)value1;
        object->unk108[LAYER_TOSCALEX] = move->x;
        object->unk108[LAYER_TOSCALEY] = move->y;
        object->unk108[LAYER_DSCALEX] = (object->unk108[LAYER_TOSCALEX] - object->scaleX) / move->n;
        object->unk108[LAYER_DSCALEY] = (object->unk108[LAYER_TOSCALEY] - object->scaleY) / move->n;
        object->unk104 |= 0x20;
        break;
    case 0xF:
        if (number2 == -1) {
            v = object->node.vtx;
            object->unk100 = v->a;
            object->unk108[LAYER_DALPHA] = -object->unk100 / number1;
        } else {
            number1 -= 1.0f;
            object->unk108[LAYER_DALPHA] = -255.0f / number1;
            object->unk100 = 255.0f - object->unk108[LAYER_DALPHA] * 2;
        }
        object->unk104 |= 4;
        object->unk104 &= ~0x208;
        break;
    case 0x10:
        number1 -= 1.0f;
        object->unk108[LAYER_DALPHA] = 255.0f / number1;
        object->unk100 = -(object->unk108[LAYER_DALPHA] * 2);
        object->node.unk18 = 5;
        object->unk104 |= 8;
        object->unk104 &= ~4;
        break;
    case 0x12:
        if (func_80141034_ovl5(object, 0x16, 0, 0)) {
            func_80141034_ovl5(object, 0xF, number1, number2);
        }
        break;
    case 0x13:
        if (func_80141034_ovl5(object, 0x16, 0, 0) == 0) {
            func_80141034_ovl5(object, 0x10, number1, number2);
        }
        break;
    case 0x11:
        number1 -= 1.0f;
        object->unk108[LAYER_DALPHA] = 255.0f / number1;
        object->node.unk18 = 5;
        object->unk104 |= 8;
        object->unk104 &= ~4;
        break;
    case 0x14:
        if (number1 == 0) {
            func_80141034_ovl5(object, 8, 0xFFFF9000, 0);
        } else {
            func_80141034_ovl5(object, 8, 0xFFFFFFFF, 0);
        }
        break;
    case 0x17:
        if (number1) {
            scale = 1.2f;
            func_80141034_ovl5(object, 0x14, 0, 0);
            func_80141034_ovl5(object, 6, (intptr_t)&scale, (intptr_t)&scale);
            if (object->node.work != NULL) {
                object->node.work->unk24 = 10.0f;
            }
        } else {
            scale = 1.0f;
            func_80141034_ovl5(object, 0x14, 1, 0);
            func_80141034_ovl5(object, 6, (intptr_t)&scale, (intptr_t)&scale);
            if (object->node.work != NULL) {
                object->node.work->unk24 = 20.0f;
            }
        }
        break;
    case 0x24:
        if (number1 == 0) {
            func_80141034_ovl5(object, 8, 0xFF7F7F7F, 0);
        } else {
            func_80141034_ovl5(object, 8, 0xFFFFFFFF, 0);
        }
        break;
    case 0x23:
        if (number1) {
            if (number2) {
                func_80141034_ovl5(object, 8, 0xFFFFFF64, 0);
            } else {
                func_80141034_ovl5(object, 8, 0xFFFFFFFF, 0);
            }
        } else {
            if (number2) {
                func_80141034_ovl5(object, 8, 0xFF8C8C3F, 0);
            } else {
                func_80141034_ovl5(object, 8, 0xFF828296, 0);
            }
        }
        break;
    case 0x18:
        if (number1) {
            object->node.work->unk24 = 5.0f;
            scale = 1.215f;
            func_8000F944(&object->picture, object->fileId, object->paletteId);
        } else {
            scale = 1.0f;
            object->node.work->unk24 = 10.0f;
            func_80142098_ovl5(&object->picture);
        }
        break;
    case 0x19:
        if (number1) {
            func_80141034_ovl5(object, 8, 0xFFFFD000, 0);
        } else {
            func_80141034_ovl5(object, 8, 0xFFFFFFFF, 0);
        }
        break;
    case 0x1A:
        object->unk100 = 223.0f;
        object->unk108[LAYER_DALPHA] = 0.0f;
        object->unk104 |= 0x10;
        break;
    case 0x1B:
        object->unk108[LAYER_DSCALEX] = 0.1f;
        object->unk108[LAYER_DSCALEY] = 0.1f;
        object->unk108[LAYER_DY] = -0.5f;
        object->unk130 = 1;
        object->unk104 |= 0x40;
        break;
    case 0x1C:
        func_80141034_ovl5(object, 7, 0, 0);
        if (object->unk130 != 0) {
            object->node.unk18 = 0x80;
            object->unk104 &= ~0x40;
            object->unk130 = 0;
            func_8000F944(&object->picture, object->fileId, object->paletteId);
        }
        break;
    case 0x1D:
        if (number1) {
            object->unk108[LAYER_DX] = 0.0f;
            object->unk108[LAYER_DY] = 1.0f;
        } else {
            object->unk108[LAYER_DX] = 3.1415927f;
            object->unk108[LAYER_DY] = -1.0f;
        }
        object->unk104 |= 0x80;
        break;
    case 0x15:
        return object->node.unk18 != 0x80;
    case 0x16:
        if (object->node.unk18 != 0x80 && !(object->unk104 & 4)) {
            return 1;
        }
        break;
    case 0x1F:
        object->unk138 = number1;
        break;
    case 0x1E:
        /* the quads' colours: number2 RGBA16 entries at value1, each shaded per corner */
        v = object->node.vtx;
        colours = (u16 *)value1;
        for (i = 0; i < number2; i++, colours++) {
            for (j = 0; j < 4; j++) {
                s16 red;
                s16 green;
                s16 blue;

                colour = 0xFF000000 | ((*colours >> 11) << 19) | ((*colours << 5) & 0xF800) | ((*colours << 2) & 0xF8);
                red = ((colour & 0xFF0000) >> 16) * shade.v[j];
                green = ((colour & 0xFF00) >> 8) * shade.v[j];
                blue = (colour & 0xFF) + shade.v[j]; /* a sum, not a product as for red and green */
                v->r = clamp_colour(red);
                v->g = clamp_colour(green);
                v->b = clamp_colour(blue);
                v++;
            }
        }
        break;
    case 0x21:
        object->unk100 = 223.0f;
        object->unk108[LAYER_DALPHA] = 0.0f;
        object->unk104 |= 0x200;
        break;
    case 0x22:
        if (number1) {
            object->unk108[LAYER_DALPHA] = -1.5707964f;
            object->unk104 |= 0x400;
        } else {
            func_80141034_ovl5(object, 8, 0xFFFFFFFF, 0);
            object->unk104 &= ~0x400;
        }
        break;
    case 0x25:
        if (number1) {
            object->unk108[LAYER_DANGLE] = -1.5707964f;
            object->unk104 |= 0x800;
        } else {
            func_80141034_ovl5(object, 8, 0xFFFFFFFF, 0);
            object->unk104 &= ~0x800;
        }
        break;
    case 0x27:
        if (number1) {
            object->unk108[LAYER_DALPHA] = 0.0f;
        } else {
            object->unk108[LAYER_DALPHA] = 3.1415927f;
        }
        object->unk100 = 127.0f;
        object->unk104 |= 0x1000;
        break;
    case 0x28:
        object->unk108[LAYER_DANGLE] = 0.0f;
        object->unk104 |= 0x2000;
        break;
    case 0x29:
        object->child = NULL;
        object->next = NULL;
        object->unk104 = 0;
        object->fileId = 0;
        object->paletteId = 0;
        if (object->node.vtx != NULL) {
            func_8000093C(object->node.vtx);
            object->node.vtx = NULL;
        }
        object->node.unk1B = 0;
        if (number1 == 0) {
            func_80140918_ovl5(&object->picture);
        } else {
            func_801407C0_ovl5(&object->picture);
        }
        break;
    case 0x2A:
        dl = object->node.dl;
        if (dl != NULL) {
            gSPEndDisplayList(dl++);
        }
        break;
    }
    return 0;
}
#else
/* Runs operation op on one object. arg2 and arg3 are numbers or pointers, as the operation needs. `scale` in case 0x18 is set but never used. */
s32 func_80141034_ovl5(Obj *p, s32 op, s32 arg2, s32 arg3) {
    f32 m[4][4];
    Shade shade = D_8014DDDC;
    f32 scale;
    s32 i, j;
    Vtx *v;
    u16 *src;
    u32 c;
    Gfx *dl;

    switch (op) {
    case 0:
        if (arg2 & 0x8000) {
            arg2 &= ~8;
            func_80141034_ovl5(p, 7, 0xFF, 0);
        }
        p->unk20 = arg2;
        if (p->unk1C != NULL) {
            *(f32 *)(p->unk1C + 0x24) = arg3;
        }
        break;
    case 1:
        if (arg2 & 0x8000) {
            arg2 &= ~8;
            func_80141034_ovl5(p, 7, 0xFF, 0);
        }
        p->unk20 = arg2;
        break;
    case 0xA:
        if (p->unk1C != NULL) {
            *(f32 *)(p->unk1C + 0x24) = arg2;
        }
        break;
    case 0x26:
        p->unk0 = NULL;
        p->unk4 = NULL;
        break;
    case 2: /* position (numbers) */
        p->unkEC = arg2;
        p->unkF0 = arg3;
        SET_MATRIX(p);
        p->unk104 &= ~1;
        break;
    case 3: /* position (f32 *) */
        p->unkEC = *(f32 *)arg2;
        p->unkF0 = *(f32 *)arg3;
        SET_MATRIX(p);
        p->unk104 &= ~1;
        break;
    case 4: /* move by */
        p->unkEC += arg2;
        p->unkF0 += arg3;
        SET_MATRIX(p);
        p->unk104 &= ~1;
        break;
    case 0x20: /* get the position */
        *(f32 *)arg2 = p->unkEC;
        *(f32 *)arg3 = p->unkF0;
        break;
    case 5: /* angle in degrees */
        p->unkF4 = arg2 * (3.141593f / 180.0f);
        SET_MATRIX(p);
        break;
    case 6: /* scale (f32 *) */
        p->unkF8 = *(f32 *)arg2;
        p->unkFC = *(f32 *)arg3;
        SET_MATRIX(p);
        p->unk104 &= ~0x20;
        break;
    case 7: /* alpha */
        v = p->unk14;
        for (i = 0; i < p->unk23; i++, v++) {
            v->a = arg2;
        }
        break;
    case 8: /* colour */
        v = p->unk14;
        for (i = 0; i < p->unk23; i++, v++) {
            v->r = (arg2 & 0xFF0000) >> 16;
            v->g = (arg2 & 0xFF00) >> 8;
            v->b = arg2 & 0xFF;
        }
        break;
    case 9: /* colour and alpha */
        v = p->unk14;
        for (i = 0; i < p->unk23; i++, v++) {
            v->r = (arg2 & 0xFF0000) >> 16;
            v->g = (arg2 & 0xFF00) >> 8;
            v->b = arg2 & 0xFF;
            v->a = (arg2 & 0xFF000000) >> 24;
        }
        break;
    case 0xB: /* move to (Arg *) */
        p->unk120 = ((Arg *)arg2)->x;
        p->unk124 = ((Arg *)arg2)->y;
        p->unk108 = (p->unk120 - p->unkEC) / ((Arg *)arg2)->n;
        p->unk10C = (p->unk124 - p->unkF0) / ((Arg *)arg2)->n;
        p->unk104 |= 1;
        break;
    case 0xC: /* move by (Arg *) */
        p->unk120 = p->unkEC + ((Arg *)arg2)->x;
        p->unk124 = p->unkF0 + ((Arg *)arg2)->y;
        p->unk108 = (p->unk120 - p->unkEC) / ((Arg *)arg2)->n;
        p->unk10C = (p->unk124 - p->unkF0) / ((Arg *)arg2)->n;
        p->unk104 |= 1;
        break;
    case 0xD: /* turn once in arg2 frames */
        p->unk110 = 6.2831855f / arg2;
        p->unk104 |= 2;
        break;
    case 0xE: /* scale to (Arg *) */
        p->unk128 = ((Arg *)arg2)->x;
        p->unk12C = ((Arg *)arg2)->y;
        p->unk114 = (p->unk128 - p->unkF8) / ((Arg *)arg2)->n;
        p->unk118 = (p->unk12C - p->unkFC) / ((Arg *)arg2)->n;
        p->unk104 |= 0x20;
        break;
    case 0xF: /* fade out in arg2 frames */
        if (arg3 == -1) {
            p->unk100 = p->unk14->a;
            p->unk11C = -p->unk100 / arg2;
        } else {
            arg2 -= 1.0f;
            p->unk11C = -255.0f / arg2;
            p->unk100 = 255.0f - p->unk11C * 2;
        }
        p->unk104 |= 4;
        p->unk104 &= ~0x208;
        break;
    case 0x10: /* fade in */
        arg2 -= 1.0f;
        p->unk11C = 255.0f / arg2;
        p->unk100 = -(p->unk11C * 2);
        p->unk20 = 5;
        p->unk104 |= 8;
        p->unk104 &= ~4;
        break;
    case 0x12:
        if (func_80141034_ovl5(p, 0x16, 0, 0)) {
            func_80141034_ovl5(p, 0xF, arg2, arg3);
        }
        break;
    case 0x13:
        if (func_80141034_ovl5(p, 0x16, 0, 0) == 0) {
            func_80141034_ovl5(p, 0x10, arg2, arg3);
        }
        break;
    case 0x11:
        arg2 -= 1.0f;
        p->unk11C = 255.0f / arg2;
        p->unk20 = 5;
        p->unk104 |= 8;
        p->unk104 &= ~4;
        break;
    case 0x14:
        if (arg2 == 0) {
            func_80141034_ovl5(p, 8, 0xFFFF9000, 0);
        } else {
            func_80141034_ovl5(p, 8, 0xFFFFFFFF, 0);
        }
        break;
    case 0x17:
        if (arg2) {
            scale = 1.2f;
            func_80141034_ovl5(p, 0x14, 0, 0);
            func_80141034_ovl5(p, 6, (s32)&scale, (s32)&scale);
            if (p->unk1C != NULL) {
                *(f32 *)(p->unk1C + 0x24) = 10.0f;
            }
        } else {
            scale = 1.0f;
            func_80141034_ovl5(p, 0x14, 1, 0);
            func_80141034_ovl5(p, 6, (s32)&scale, (s32)&scale);
            if (p->unk1C != NULL) {
                *(f32 *)(p->unk1C + 0x24) = 20.0f;
            }
        }
        break;
    case 0x24:
        if (arg2 == 0) {
            func_80141034_ovl5(p, 8, 0xFF7F7F7F, 0);
        } else {
            func_80141034_ovl5(p, 8, 0xFFFFFFFF, 0);
        }
        break;
    case 0x23:
        if (arg2) {
            if (arg3) {
                func_80141034_ovl5(p, 8, 0xFFFFFF64, 0);
            } else {
                func_80141034_ovl5(p, 8, 0xFFFFFFFF, 0);
            }
        } else {
            if (arg3) {
                func_80141034_ovl5(p, 8, 0xFF8C8C3F, 0);
            } else {
                func_80141034_ovl5(p, 8, 0xFF828296, 0);
            }
        }
        break;
    case 0x18:
        if (arg2) {
            *(f32 *)(p->unk1C + 0x24) = 5.0f;
            scale = 1.215f;
            func_8000F944(&p->unkE4, p->unk134, p->unk136);
        } else {
            scale = 1.0f;
            *(f32 *)(p->unk1C + 0x24) = 10.0f;
            func_80142098_ovl5(&p->unkE4);
        }
        break;
    case 0x19:
        if (arg2) {
            func_80141034_ovl5(p, 8, 0xFFFFD000, 0);
        } else {
            func_80141034_ovl5(p, 8, 0xFFFFFFFF, 0);
        }
        break;
    case 0x1A:
        p->unk100 = 223.0f;
        p->unk11C = 0.0f;
        p->unk104 |= 0x10;
        break;
    case 0x1B:
        p->unk114 = 0.1f;
        p->unk118 = 0.1f;
        p->unk10C = -0.5f;
        p->unk130 = 1;
        p->unk104 |= 0x40;
        break;
    case 0x1C:
        func_80141034_ovl5(p, 7, 0, 0);
        if (p->unk130 != 0) {
            p->unk20 = 0x80;
            p->unk104 &= ~0x40;
            p->unk130 = 0;
            func_8000F944(&p->unkE4, p->unk134, p->unk136);
        }
        break;
    case 0x1D:
        if (arg2) {
            p->unk108 = 0.0f;
            p->unk10C = 1.0f;
        } else {
            p->unk108 = 3.1415927f;
            p->unk10C = -1.0f;
        }
        p->unk104 |= 0x80;
        break;
    case 0x15: /* in use? */
        return p->unk20 != 0x80;
    case 0x16:
        if (p->unk20 != 0x80 && !(p->unk104 & 4)) {
            return 1;
        }
        break;
    case 0x1F:
        p->unk138 = arg2;
        break;
    case 0x1E: /* colours of the quads from a u16 table, shaded per vertex */
        v = p->unk14;
        src = (u16 *)arg2;
        for (i = 0; i < arg3; i++, src++) {
            for (j = 0; j < 4; j++) {
                s16 r, g, b;

                c = 0xFF000000 | ((*src >> 11) << 19) | ((*src << 5) & 0xF800) | ((*src << 2) & 0xF8);
                r = ((c & 0xFF0000) >> 16) * shade.v[j];
                if (r < 0) {
                    r = 0;
                } else if (r > 255) {
                    r = 255;
                }
                g = ((c & 0xFF00) >> 8) * shade.v[j];
                if (g < 0) {
                    g = 0;
                } else if (g > 255) {
                    g = 255;
                }
                b = (c & 0xFF) + shade.v[j]; /* a sum, not a product as for r and g */
                if (b < 0) {
                    b = 0;
                } else if (b > 255) {
                    b = 255;
                }
                v->r = r;
                v->g = g;
                v->b = b;
                v++;
            }
        }
        break;
    case 0x21:
        p->unk100 = 223.0f;
        p->unk11C = 0.0f;
        p->unk104 |= 0x200;
        break;
    case 0x22:
        if (arg2) {
            p->unk11C = -1.5707964f;
            p->unk104 |= 0x400;
        } else {
            func_80141034_ovl5(p, 8, 0xFFFFFFFF, 0);
            p->unk104 &= ~0x400;
        }
        break;
    case 0x25:
        if (arg2) {
            p->unk110 = -1.5707964f;
            p->unk104 |= 0x800;
        } else {
            func_80141034_ovl5(p, 8, 0xFFFFFFFF, 0);
            p->unk104 &= ~0x800;
        }
        break;
    case 0x27:
        if (arg2) {
            p->unk11C = 0.0f;
        } else {
            p->unk11C = 3.1415927f;
        }
        p->unk100 = 127.0f;
        p->unk104 |= 0x1000;
        break;
    case 0x28:
        p->unk110 = 0.0f;
        p->unk104 |= 0x2000;
        break;
    case 0x29: /* free */
        p->unk0 = NULL;
        p->unk4 = NULL;
        p->unk104 = 0;
        p->unk134 = 0;
        p->unk136 = 0;
        if (p->unk14 != NULL) {
            func_8000093C(p->unk14);
            p->unk14 = NULL;
        }
        p->unk23 = 0;
        if (arg2 == 0) {
            func_80140918_ovl5(&p->unkE4);
        } else {
            func_801407C0_ovl5(&p->unkE4);
        }
        break;
    case 0x2A: /* empty display list */
        dl = p->unk18;
        if (dl != NULL) {
            gSPEndDisplayList(dl++);
        }
        break;
    }
    return 0;
}
#endif
