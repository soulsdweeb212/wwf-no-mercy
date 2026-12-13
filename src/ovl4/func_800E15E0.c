#include "common.h"

extern s16 D_80154632;
extern s16 D_80154634;
void func_800DDA6C();
void func_800E1454(s16 arg0, s16 arg1);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800E1540 */
void func_800E1540(u8 *arg0, u32 arg1, u32 arg2, s32 arg3);
#endif
s32 func_800E15E0(u8 *arg0, s32 arg1, s32 arg2)
{
  u8 *p = arg0 + 4;
  unsigned char new_var;
  s32 v = (arg2 * 0xA0) + arg1;
  if (v < 0)
  {
    if (arg0)
    {
      v += 7;
    }
    else
    {
      v += 7;
    }
  }
  do
  {
    new_var = *(p = &p[v >> 3]);
    new_var = new_var & (0x80 >> (arg1 & 7));
    return new_var;
  }
  while (0);
}
