#include "common.h"

extern s16 D_800845F0[4][3][2];
extern s8 D_80052840[];
extern f64 D_80055DD0;
extern f32 D_800A1184[][23][31];
void func_80022448(s16, s16, s32, s32, f32, f32, f32);
void func_80022178(void)
{
  s32 i;
  s32 j;
  s16 idx;
  s16 mask;
  f32 x;
  f32 y;
  f32 z;
  f32 t;
  f32 two = 2.0f;
  f64 half = D_80055DD0;
  for (i = 0; i < 4; i++)
  {
    for (j = 0; j < 3; j++)
    {
      idx = D_800845F0[i][j][0];
      mask = D_800845F0[i][j][1];
      if ((idx >= 0) && (mask != 0))
      {
        if ((mask & 3) == 3)
        {
          x = (x = D_800A1184[idx][D_80052840[(s16) (mask & (~1))]][0]) + D_800A1184[idx][D_80052840[(s16) (mask & (~2))]][0];
          x = x * half;
          z = (z = D_800A1184[idx][D_80052840[(s16) (mask & (~1))]][2]) + D_800A1184[idx][D_80052840[(s16) (mask & (~2))]][2];
          z = z * half;
          y = D_800A1184[idx][D_80052840[(s16) (mask & (~1))]][1] - two;
          y = y + (D_800A1184[idx][D_80052840[(s16) (mask & (~2))]][1] - two);
          y = y * half;
        }
        else
        {
          x = D_800A1184[idx][D_80052840[mask]][0];
          z = D_800A1184[idx][D_80052840[mask]][2];
          y = D_800A1184[idx][D_80052840[mask]][1] - two;
        }
        switch (i)
        {
          case 1:
            t = x;
            x = z;
            z = t;
            break;
          case 2:
            z = -z;
            break;
          case 3:
            t = x;
            x = z;
            z = -t;
          break;
        }
        func_80022448(i, j, 0, 6, x, z, y);
      }
    }
  }
}
