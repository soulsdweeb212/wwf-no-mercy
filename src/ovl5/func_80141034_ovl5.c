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
void func_8000F944(Image *, s16, s16);
void func_80001E08(f32 (*)[4], f32 (*)[4], f32 (*)[4]);
void func_80141E98_ovl5(f32 (*)[4], f32, f32, f32, f32, f32);
void func_80140918_ovl5(Image *);
void func_801407C0_ovl5(Image *);
void func_80142098_ovl5(Image *);
extern f32 D_8016CA38[4][4];
extern Shade D_8014DDDC;

#define SET_MATRIX(p) \
    func_80141E98_ovl5(m, p->unkEC, p->unkF0, p->unkF4, p->unkF8, p->unkFC); \
    func_80001E08(m, D_8016CA38, p->unkA4)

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
