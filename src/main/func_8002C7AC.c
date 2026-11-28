#include "common.h"

extern f64 D_80055FD8;
extern f64 D_80055FE0;
extern f64 D_80055FE8;
extern f64 D_80055FF0;
s16 func_8002C7AC(f64 a, f64 b, s32 n, u16 *out)
{
  f64 t;
  f64 u;
  f64 v;
  f64 inv;
  s32 i;
  s32 j;
  s16 ret;
  int new_var;
  s32 w;
  if (n == 0)
  {
    if (a <= b)
    {
      *out = 0xFFFF;
      return 0x7FFF;
    }
    *out = 0;
    return -0x8000;
  }
  inv = D_80055FD8 / ((f64) n);
  if (b < D_80055FD8)
  {
    b = D_80055FD8;
  }
  if (a <= 0.0)
  {
    a = D_80055FD8;
  }
  t = ((b - a) * inv) * D_80055FE0;
  i = (s32) t;
  u = (t - ((f64) ((s16) i))) + D_80055FD8;
  j = (s32) u;
  v = (u - ((f64) ((s16) j))) * D_80055FE8;
  new_var = 1;
  ret = (i - new_var) + j;
  if (!(v >= D_80055FF0))
  {
    w = (s32) v;
  }
  else
  {
    w = (s32) (v - D_80055FF0);
    w |= 0x80000000;
  }
  *out = w;
  return ret;
}
