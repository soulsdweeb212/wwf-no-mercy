#include "common.h"

typedef struct E
{
  s16 a;
  s16 b;
  f32 f4;
  f32 f8;
  f32 fC;
  f32 f10;
  f32 f14;
  f32 f18;
  f32 f1C;
  f32 f20;
  f32 f24;
} E;
extern u8 D_80052884[];
extern u8 D_80052888[];
extern f64 D_80055DD8;
extern f64 D_80055DE0;
extern E D_80084410[][3];
void func_80022448(s16 arg0, s16 arg1, s16 arg2, s16 arg3, f32 arg4, f32 arg5, f32 arg6)
{
  f32 ft2;
  f32 fv1;
  E *new_var;
  f32 ft0;
  s32 v1;
  E *e;
  ft2 = arg6;
  ft2 = ft2 - ((f32) D_80052888[arg1]);
  v1 = D_80052884[arg0];
  fv1 = arg5;
  fv1 = fv1 - 230.0f;
  ft0 = arg4;
  if (v1 < 2)
  {
    ft0 = -ft0;
  }
  if (ft0 > 180.0f)
  {
    ft0 = 180.0f;
  }
  if (ft0 < (-180.0f))
  {
    ft0 = -180.0f;
  }
  e = (new_var = &D_80084410[v1][arg1]);
  e->f4 = ft0;
  e->f8 = ft2;
  e->fC = fv1;
  if (arg3 != 0)
  {
    f32 d = D_80055DD8 / ((f64) arg3);
    e->f14 = (-ft2) * D_80055DE0;
    e->f18 = (-fv1) * D_80055DE0;
    e->f20 = (e->f14 - e->f8) * d;
    e->f24 = (e->f18 - e->fC) * d;
  }
  else
  {
    e->f14 = 0.0f;
    e->f18 = 0.0f;
    e->f20 = 0.0f;
    e->f24 = 0.0f;
  }
  e->a = arg2;
  e->b = arg3;
}
