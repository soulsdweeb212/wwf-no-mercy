#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx */
typedef struct { u32 w0, w1; } Gfx;
#endif
#ifdef TARGET_PC
/* PC: pal is the palette's address, a u32 on the N64. */
typedef struct { u8 *hdr; u16 *pal; } Img;
#else
typedef struct { u8 *hdr; u32 pal; } Img;
#endif
#ifdef TARGET_PC
typedef SceneNode DLObj; /* PC: port.h's record, whose addresses take 8 bytes each */
#else
typedef struct { char pad[0x10]; Gfx * volatile dl; char pad14[5]; u8 unk19; } DLObj;
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800007D4 */
Gfx *func_800007D4(u32);
#endif
void func_8000161C(void *);
void func_80001684(void *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000F3B0 */
void func_8000F3B0(Gfx **, void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32);
#endif

void func_8000FA54(DLObj *obj, Img *img, f32 x, f32 y) {
    Gfx * volatile gfx;
    Gfx *t;
    u32 size;

    if (obj->dl == NULL) {
        if (img != NULL && x == 0.0) {
#ifdef TARGET_PC
            /* PC: a command has 8 bytes on the N64 and 16 here. */
            size = 0xA00 / 8 * sizeof(Gfx);
#else
            size = 0xA00;
#endif
        } else {
#ifdef TARGET_PC
            size = (u32)x * sizeof(Gfx);
#else
            size = (u32)x * 8;
#endif
        }
        obj->dl = func_800007D4(size);
        do {
            func_80001684(obj, 0);
        } while (0);
        func_8000161C(obj);
        obj->unk19 = 1;
    }
    t = obj->dl;
    *(Gfx **)&gfx = t;
    if (img != NULL) {
        t[0].w0 = 0xE200001C; t[0].w1 = 0x0F0A7008;
        t[1].w0 = 0xFCFFFFFF; t[1].w1 = 0xFFFCF279;
        t[2].w0 = 0xE3000A01; t[2].w1 = 0;
        t[3].w0 = 0xE3001201; t[3].w1 = 0;
        t[4].w0 = 0xE3000C00; t[4].w1 = 0;
        gfx = t + 1; gfx = t + 2; gfx = t + 3; gfx = t + 4; gfx = t + 5;
        if (img->hdr[2] != 1) {
#ifdef TARGET_PC
            t[5].w0 = 0xFD100000; t[5].w1 = DL_ADDR(img->pal);
#else
            t[5].w0 = 0xFD100000; t[5].w1 = img->pal - 0x80000000;
#endif
            t[6].w0 = 0xE8000000; t[6].w1 = 0;
            t[7].w0 = 0xF5000100; t[7].w1 = 0x07000000;
            t[8].w0 = 0xE6000000; t[8].w1 = 0;
            t[9].w0 = 0xF0000000; t[9].w1 = 0x0703C000;
            t[10].w0 = 0xE7000000; t[10].w1 = 0;
            gfx = t + 6; gfx = t + 7; gfx = t + 8; gfx = t + 9; gfx = t + 10; gfx = t + 11;
#ifdef TARGET_PC
            /* PC: func_8000F3B0 takes the texels' address itself. */
            func_8000F3B0((Gfx **)&gfx, img->hdr + 8, 2, 0, img->hdr[0] + 1, img->hdr[1] + 1, 0x40, 0x20,
                          0, 0, img->hdr[0] + 1, img->hdr[1] + 1, x, y);
#else
            func_8000F3B0((Gfx **)&gfx, img->hdr + 0x80000008, 2, 0, img->hdr[0] + 1, img->hdr[1] + 1, 0x40, 0x20, 0, 0, img->hdr[0] + 1, img->hdr[1] + 1, x, y);
#endif
        } else {
#ifdef TARGET_PC
            t[5].w0 = 0xFD100000; t[5].w1 = DL_ADDR(img->pal);
#else
            t[5].w0 = 0xFD100000; t[5].w1 = img->pal - 0x80000000;
#endif
            t[6].w0 = 0xE8000000; t[6].w1 = 0;
            t[7].w0 = 0xF5000100; t[7].w1 = 0x07000000;
            t[8].w0 = 0xE6000000; t[8].w1 = 0;
            t[9].w0 = 0xF0000000; t[9].w1 = 0x073FC000;
            t[10].w0 = 0xE7000000; t[10].w1 = 0;
            gfx = t + 6; gfx = t + 7; gfx = t + 8; gfx = t + 9; gfx = t + 10; gfx = t + 11;
#ifdef TARGET_PC
            /* PC: func_8000F3B0 takes the texels' address itself. */
            func_8000F3B0((Gfx **)&gfx, img->hdr + 8, 2, 1, img->hdr[0] + 1, img->hdr[1] + 1, 0x20, 0x20,
                          0, 0, img->hdr[0] + 1, img->hdr[1] + 1, x, y);
#else
            func_8000F3B0((Gfx **)&gfx, img->hdr + 0x80000008, 2, 1, img->hdr[0] + 1, img->hdr[1] + 1, 0x20, 0x20, 0, 0, img->hdr[0] + 1, img->hdr[1] + 1, x, y);
#endif
        }
        {
            Gfx *u = gfx;
            gfx = u + 1;
            u[0].w0 = 0xE7000000; u[0].w1 = 0;
            gfx = u + 2;
            u[1].w0 = 0xE3000C00; u[1].w1 = 0x80000;
            gfx = u + 3;
            u[2].w0 = 0xE3001201; u[2].w1 = 0x2000;
        }
    }
    {
        Gfx *u = gfx;
        gfx = u + 1;
        u->w0 = 0xDF000000;
        u->w1 = 0;
    }
}
