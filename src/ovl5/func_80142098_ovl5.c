#include "common.h"

typedef struct {
    s16 ob[3];
    u16 flag;
    s16 tc[2];
    u8 cn[4];
} Vtx;

typedef struct {
    u8 *unk0;
    u16 *unk4;
} Image;
#ifdef TARGET_PC
/* PC: Image is the picture's SpritePair (port.h): its texture and its palette. */
_Static_assert(offsetof(Image, unk4) == offsetof(SpritePair, pal) && sizeof(Image) == sizeof(SpritePair),
               "Image follows SpritePair");
#endif

typedef struct {
    u8 pad0[0x14];
    Vtx *vtx;
    u8 pad18[8];
    u8 unk20;
    u8 pad21[2];
    s8 unk23;
    u8 pad24[0xC0];
    Image image;
    f32 x;
    f32 y;
    f32 angle;
    f32 scaleX;
    f32 scaleY;
    f32 alpha;
    s32 flags;
    f32 dx;
    f32 dy;
    f32 dAngle;
    f32 dScaleX;
    f32 dScaleY;
    f32 dAlpha;
    f32 toX;
    f32 toY;
    f32 toScaleX;
    f32 toScaleY;
    u8 pad130[0xC];
} Obj;

f32 func_80036460(f32);
f32 func_80034EF0(f32);

void func_80142098_ovl5(Image *arg0) {
    s32 i;
    u16 *p = arg0->unk4;
    s16 c;
    s16 r;
    s16 g;
    s16 b;

    for (i = 0; i < 0x10; i++, p++) {
#ifdef TARGET_PC
        /* PC: the palette keeps the N64's byte order (SpritePair.pal), so its entries are read and written
         * big-endian. */
        c = READ_BE16(p);
#else
        c = *p;
#endif
        r = (c >> 11) & 0x1F;
        g = (c >> 6) & 0x1F;
        b = (c >> 1) & 0x1F;
        if (c & 1) {
            s32 n = (s32)((r + g * 0.7f + b * 0.4f) * 0.3333333f) & 0x1F;
#ifdef TARGET_PC
            /* PC: big-endian, as above. */
            u16 grey = (n << 11) | (n << 6) | (n << 1) | 1;
            WRITE_BE16(p, grey);
#else
            *p = (n << 11) | (n << 6) | (n << 1) | 1;
#endif
        } else {
            *p = 0;
        }
    }
}
