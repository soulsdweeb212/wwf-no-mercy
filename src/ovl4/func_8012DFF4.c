#include "common.h"

extern u32 D_80159350;
extern u32 D_80159354;
extern s16 D_80159358[];
s32 func_80036110();
s32 func_8012E07C();
s32 func_8012DFF4();
s32 func_8012E07C();
static inline s16 *inline_fn(s16 *arg0, int arg1)
{
  return arg0 + arg1;
}

s32 func_8012DFF4()
{
  s32 new_var;
  s16 *p = inline_fn(D_80159358, func_80036110() & 0x1F);
  s32 old = *p;
  new_var = func_8012E07C();
  *p = new_var;
  return old;
}

