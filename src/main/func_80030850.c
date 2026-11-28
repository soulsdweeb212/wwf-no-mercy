#include "common.h"

extern u8 D_80053480;
extern s32 func_8003D760();
extern s32 func_80034AE0(s32);
s32 func_80030850(s32 a, s32 b)
{
  s32 x;
  s32 r;
  if (func_8003D760() != 0)
  {
    return -1;
  }
  x = a;
  if (D_80053480 != 0)
  {
    x -= 0x2000;
  }
  if (((a + b) & 0x1FFF) == 0)
  {
    D_80053480 = 1;
  }
  else
  {
    D_80053480 = 0;
  }
  r = func_80034AE0(x);
  *(volatile s32 *)0xA4500000 = r;
  *(volatile s32 *)0xA4500004 = b;
  return 0;
}
