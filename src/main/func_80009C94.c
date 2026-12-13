#include "common.h"

typedef struct Img_80009C94 { void *p0; u8 *data; s32 f8; s16 w; s16 h; } Img;
s32 func_80009444(Img *, s32, s32, s32, s32);
void bcopy(u8 *, u8 *, s32);

#ifdef TARGET_PC
/* PC: port_decls.h declares the text table's entry void *, because each file reads it through a view of its own. */
_Static_assert(offsetof(Img, h) == offsetof(TextSlot, height), "Img's layout");

void func_80009C94(void *slot, u8 *dst, s32 arg2) {
    Img *img = slot;
#else
void func_80009C94(Img *img, u8 *dst, s32 arg2) {
#endif
    volatile u8 tab[2];
    u8 pad[8];
    s32 i = 0;
    s32 y;
    s32 half;
    s32 x;
    u8 *d;
    u8 v;
    s32 r;
    s32 h4 = arg2 << 4;
    tab[1] = arg2;
    tab[0] = h4;
    half = img->w / 2;
    for (y = 0; y < img->h; y++) {
            x = 0;
            if (half > 0) {
#ifdef TARGET_PC
                d = dst + i;
#else
                d = (u8 *)(i + (s32)dst);
#endif
                do {
                    v = img->data[i];
                    if ((v & 0xF0) == 0 || (v & 0xF) == 0) {
                        r = func_80009444(img, x, y, v, half);
                        if (r & 0xF0) v |= tab[0];
                        if (r & 0xF) v |= tab[1];
                    }
                    *d = v;
                    x++;
                    d++;
                    i++;
                } while (x < half);
            }
    }
    bcopy(dst, img->data, img->f8);
}
