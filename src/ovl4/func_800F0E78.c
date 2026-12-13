#include "common.h"

extern s16 D_8016B5A0[];
u32 func_800F0E78(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
  s32 pad;
  s16 *p;
  u32 n;
  s32 i;
  int new_var;
  s32 key;
  new_var = 0;
  if (arg2 > 0x10)
  {
    arg2 = 0x10;
  }
  n = new_var;
  i = new_var;
  if (arg2 > new_var)
  {
    s16 *base = D_8016B5A0;
    key = (s16) arg1;
    p = base + (arg0 << 4);
    do
    {
      i++;
      n += (*p) == key;
      p++;
    }
    while (i < arg2);
  }
  if (arg3 == 0)
  {
    return n;
  }
#ifdef TARGET_PC /* on PC, the number itself, which the N64 code keeps in a pointer */
  if (arg3 == 1)
#else
  p = (s16 *)1;
  if (arg3 == (s32)p)
#endif
  {
    return n >> 31;
  }
  return 0;
}
