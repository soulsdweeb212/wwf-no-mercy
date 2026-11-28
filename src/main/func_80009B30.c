#include "common.h"

typedef struct
{
  void *p0;
  u8 *buf;
  s32 u8_;
  s16 w;
  s16 h;
} S9B;
extern s32 D_80069664;
void func_80009B30(S9B *a, s32 flags)
{
  s32 y, row, off, half, step, i, v, q, k, n, w;
  u8 *src;
  u32 val;
  s32 flag;
  step = 0xE;
  if (flags & 0x8000) step = 0x18;
  half = a->w / 2;
  y = D_80069664;
  row = 0;
  off = y * half;
  while (y < ((a->h - D_80069664) + 1))
  {
    v = step - (row % step);
    q = v - 1;
    if (q < 0) q = v + 2;
    i = half - 1;
    k = q >> 2;
    n = k / 2;
    w = n - (-1);
    src = a->buf + ((half - w) + off);
    if (n < i)
    {
      flag = k & 1;
      k = n;
      do
      {
        if (src == 0) val = src[0];
        else val = src[0] | (src[-1] << 8);
        if (flag) val = val >> 4;
        a->buf[i + off] = val;
        i--;
        src--;
      } while (k < i);
    }
    if (i >= 0)
    {
      do
      {
        a->buf[i + off] = 0;
        i--;
      } while (0 <= i);
    }
    y++;
    row++;
    off += half;
  }
}
