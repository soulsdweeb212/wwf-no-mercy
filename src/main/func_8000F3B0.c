#include "common.h"

#define SHL(v, s, w) (((u32)(v) & ((1 << (w)) - 1)) << (s))
#ifdef TARGET_PC
/* PC: a command word is pointer-wide; a word that holds no address is cast to u32 (port.h), and GW_IMG writes the one
 * that holds the texels' address. */
#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }
#define GW_IMG(pkt, a, p) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = DL_ADDR(p); }
#else
#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (a); _g->w1 = (b); }
#endif
#ifndef TARGET_PC /* on PC, port.h defines Gfx */
typedef struct 
{
  u32 w0;
  u32 w1;
} Gfx;
#endif
#ifdef TARGET_PC /* on PC, img is the address of the texels */
void func_8000F3B0(Gfx **dl, const void *img, char fmt, u32 siz, u32 width, s32 height, u32 stepx, u32 stepy, s32 x0,
                   s32 y0, s32 x1, s32 y1, f32 sx, f32 sy)
#else
void func_8000F3B0(Gfx **dl, u32 img, char fmt, u32 siz, u32 width, s32 height, u32 stepx, u32 stepy, s32 x0, s32 y0, s32 x1, s32 y1, f32 sx, f32 sy)
#endif
{
  Gfx *g = *dl;
  s32 x;
  s32 y;
  s32 tx;
  s32 ty;
  s32 uls;
  s32 ult;
  s32 lrs;
  s32 lrt;
  s32 xh;
  s32 yh;
  f32 fs;
  f32 ft;
  u32 xlim;
  u32 ylim;
#ifdef TARGET_PC
  (void)height;
#endif
  ty = sy;
  for (y = y0; y < y1; y += stepy, ty += stepy)
  {
    xlim = x1 - 1;
    ylim = y1 - 1;
    tx = sx;
    for (x = x0; x < x1; x += stepx, tx += stepx)
    {
      fs = ((f32) x) - 0.5;
      ft = ((f32) y) - 0.5;
      uls = x - 1;
      if (uls < 0)
      {
        uls = 0;
      }
      lrs = x + stepx;
      if (lrs > xlim)
      {
        lrs = xlim;
      }
      ult = y - 1;
      if (ult < 0)
      {
        ult = 0;
      }
      lrt = y + stepy;
      if (lrt > ylim)
      {
        lrt = ylim;
      }
      switch (siz)
      {
        case 0:
#ifdef TARGET_PC
          GW_IMG(g++, ((SHL(0xFD, 24, 8) | SHL(fmt, 21, 3)) | SHL(1, 19, 2)) | SHL((width >> 1) - 1, 0, 12), img);
#else
          GW(g++, ((SHL(0xFD, 24, 8) | SHL(fmt, 21, 3)) | SHL(1, 19, 2)) | SHL((width >> 1) - 1, 0, 12), img - 0x80000000);
#endif
          GW(g++, ((SHL(0xF5, 24, 8) | SHL(fmt, 21, 3)) | SHL(1, 19, 2)) | SHL(((((lrs - uls) + 1) >> 1) + 7) >> 3, 9, 9), 0x07080200);
          GW(g++, 0xE6000000, 0);
          GW(g++, (SHL(0xF4, 24, 8) | SHL(uls << 1, 12, 12)) | SHL(ult << 2, 0, 12), (SHL(7, 24, 3) | SHL(lrs << 1, 12, 12)) | SHL(lrt << 2, 0, 12));
          GW(g++, 0xE7000000, 0);
          GW(g++, ((SHL(0xF5, 24, 8) | SHL(fmt, 21, 3)) | SHL(0, 19, 2)) | SHL(((((lrs - uls) + 1) >> 1) + 7) >> 3, 9, 9), 0x00080200);
          GW(g++, (SHL(0xF2, 24, 8) | SHL(uls << 2, 12, 12)) | SHL(ult << 2, 0, 12), SHL(lrs << 2, 12, 12) | SHL(lrt << 2, 0, 12));
          break;

        case 1:
#ifdef TARGET_PC
          GW_IMG(g++, ((SHL(0xFD, 24, 8) | SHL(fmt, 21, 3)) | SHL(1, 19, 2)) | SHL(width - 1, 0, 12), img);
#else
          GW(g++, ((SHL(0xFD, 24, 8) | SHL(fmt, 21, 3)) | SHL(1, 19, 2)) | SHL(width - 1, 0, 12), img - 0x80000000);
#endif
          GW(g++, ((SHL(0xF5, 24, 8) | SHL(fmt, 21, 3)) | SHL(1, 19, 2)) | SHL((((lrs - uls) + 1) + 7) >> 3, 9, 9), 0x07080200);
          GW(g++, 0xE6000000, 0);
          GW(g++, (SHL(0xF4, 24, 8) | SHL(uls << 2, 12, 12)) | SHL(ult << 2, 0, 12), (SHL(7, 24, 3) | SHL(lrs << 2, 12, 12)) | SHL(lrt << 2, 0, 12));
          GW(g++, 0xE7000000, 0);
          GW(g++, ((SHL(0xF5, 24, 8) | SHL(fmt, 21, 3)) | SHL(1, 19, 2)) | SHL((((lrs - uls) + 1) + 7) >> 3, 9, 9), 0x00080200);
          GW(g++, (SHL(0xF2, 24, 8) | SHL(uls << 2, 12, 12)) | SHL(ult << 2, 0, 12), SHL(lrs << 2, 12, 12) | SHL(lrt << 2, 0, 12));
          break;

        case 2:
#ifdef TARGET_PC
          GW_IMG(g++, ((SHL(0xFD, 24, 8) | SHL(fmt, 21, 3)) | SHL(2, 19, 2)) | SHL(width - 1, 0, 12), img);
#else
          GW(g++, ((SHL(0xFD, 24, 8) | SHL(fmt, 21, 3)) | SHL(2, 19, 2)) | SHL(width - 1, 0, 12), img - 0x80000000);
#endif
          GW(g++, ((SHL(0xF5, 24, 8) | SHL(fmt, 21, 3)) | SHL(2, 19, 2)) | SHL(((((lrs - uls) + 1) * 2) + 7) >> 3, 9, 9), 0x07080200);
          GW(g++, 0xE6000000, 0);
          GW(g++, (SHL(0xF4, 24, 8) | SHL(uls << 2, 12, 12)) | SHL(ult << 2, 0, 12), (SHL(7, 24, 3) | SHL(lrs << 2, 12, 12)) | SHL(lrt << 2, 0, 12));
          GW(g++, 0xE7000000, 0);
          GW(g++, ((SHL(0xF5, 24, 8) | SHL(fmt, 21, 3)) | SHL(2, 19, 2)) | SHL(((((lrs - uls) + 1) * 2) + 7) >> 3, 9, 9), 0x00080200);
          GW(g++, (SHL(0xF2, 24, 8) | SHL(uls << 2, 12, 12)) | SHL(ult << 2, 0, 12), SHL(lrs << 2, 12, 12) | SHL(lrt << 2, 0, 12));
          break;

      }

      xh = tx + stepx;
      if (xh > ((u32) (tx + (x1 - x))))
      {
        xh = tx + (x1 - x);
      }
      if (xh > 0x1E0)
      {
        xh = 0x1E0;
      }
      yh = ty + stepy;
      if (yh > ((u32) (ty + (y1 - y))))
      {
        yh = ty + (y1 - y);
      }
      if (yh > 0xF0)
      {
        yh = 0xF0;
      }
      xh <<= 2;
      yh <<= 2;
      {
        Gfx *_g = g++;
        s32 xl;
        s32 yl;
        _g->w0 = (SHL(0xE4, 24, 8) | SHL(xh, 12, 12)) | SHL(yh, 0, 12);
        xl = tx << 2;
        yl = ty << 2;
        _g->w1 = (SHL(0, 24, 3) | SHL(xl, 12, 12)) | SHL(yl, 0, 12);
      }
      GW(g++, 0xE1000000, (((s32) (fs * 32.0f)) << 16) | (((s32) (ft * 32.0f)) & 0xFFFF));
      GW(g++, 0xF1000000, 0x04000400);
    }

  }

  *dl = g;
}
