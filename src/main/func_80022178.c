#include "common.h"

extern s16 D_800845F0[4][3][2];
extern s8 D_80052840[];
extern f64 D_80055DD0;
#ifdef TARGET_PC
/* PC: D_800A1184 is inside the object at D_800A1130. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through that object. */
extern u8 D_800A1130[];
#define D_800A1184 ((f32 (*)[23][31])(D_800A1130 + 0x54))
#else
extern f32 D_800A1184[][23][31];
#endif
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
#ifdef TARGET_PC
          /* PC: the N64 text stores to x twice in one expression, and C does not say which store comes last. */
          x = D_800A1184[idx][D_80052840[(s16) (mask & (~1))]][0] + D_800A1184[idx][D_80052840[(s16) (mask & (~2))]][0];
#else
          x = (x = D_800A1184[idx][D_80052840[(s16) (mask & (~1))]][0]) + D_800A1184[idx][D_80052840[(s16) (mask & (~2))]][0];
#endif
          x = x * half;
#ifdef TARGET_PC
          /* PC: the N64 text stores to z twice in one expression, and C does not say which store comes last. */
          z = D_800A1184[idx][D_80052840[(s16) (mask & (~1))]][2] + D_800A1184[idx][D_80052840[(s16) (mask & (~2))]][2];
#else
          z = (z = D_800A1184[idx][D_80052840[(s16) (mask & (~1))]][2]) + D_800A1184[idx][D_80052840[(s16) (mask & (~2))]][2];
#endif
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
