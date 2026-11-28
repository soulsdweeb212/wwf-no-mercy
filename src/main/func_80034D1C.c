#include "common.h"

void func_80038820(void *);
f32 func_80034EF0(f32);
f32 func_80036460(f32);
void func_80038A60(f32 *, f32 *, f32 *);
extern f32 D_80053760;
void func_80038880(void *, void *);
void func_80034D1C(void *out, f32 ang, f32 x, f32 y, f32 z)
{
  f32 m[16];
  float new_var;
  f32 pad[2];
  f32 *mp;
  f32 sx;
  f32 sz;
  f32 sy;
  f32 L;
  f32 sinV;
  f32 cosV;
  f32 invL;
  mp = m;
  sx = x;
  sy = y;
  sz = z;
  func_80038A60(&sx, &sy, &sz);
  ang *= D_80053760;
  sinV = func_80036460(ang);
  cosV = func_80034EF0(ang);
  L = __builtin_sqrtf((sx * sx) + (sz * sz));
  func_80038820(mp);
  if (L != 0.0f)
  {
    invL = 1.0f / L;
    m[0] = (((-sz) * cosV) - ((sinV * sy) * sx)) * invL;
    m[4] = ((sz * sinV) - ((cosV * sy) * sx)) * invL;
    m[8] = -sx;
    new_var = 0.0f;
    m[12] = 0.0f;
    m[1] = sinV * L;
    m[5] = cosV * L;
    m[9] = -sy;
    m[13] = 0.0f;
    m[2] = ((cosV * sx) - ((sinV * sy) * sz)) * invL;
    m[6] = (((-sinV) * sx) - ((cosV * sy) * sz)) * invL;
    m[10] = -sz;
    m[14] = 0.0f;
    m[3] = 0.0f;
    m[7] = new_var;
    m[11] = 0.0f;
    m[15] = 1.0f;
  }
  func_80038880(mp, out);
}
