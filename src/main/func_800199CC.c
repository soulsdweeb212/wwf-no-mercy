#include "common.h"

extern u8 D_800A4050[];
extern s8 D_8004FCFC[];
extern void func_8000CAF8(void *, s16, s16, s32, s32, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80019550 */
extern void func_80019550(s16, s16 *, s8, s32);
#endif
void func_800199CC(s16 arg0, s16 *arg1, s8 *arg2, u8 arg3, s8 arg4)
{
  u8 t = *arg2;
  u32 base;
  u32 special;
  u32 off;
  s16 v;
  if ((*arg2) != 0)
  {
    do
    {
      off = arg0 * 0x5B0;
      base = (u32) D_800A4050;
      special = base + 0x410;
      v = *arg1;
      if (v != 0)
      {
        if (D_8004FCFC[(s8) t] == 8)
        {
          if (((s8) t) == 0x14)
          {
            func_8000CAF8((void *) (off + special), v + 1, v, arg3, 0x20, arg4, 0);
          }
          else
          {
            func_8000CAF8((void *) (off + ((((s8) t) * 0x34) + base)), v + 1, v, arg3, 0x20, 0, 0);
          }
          func_80019550(arg0, arg1, *arg2, arg3);
        }
      }
      arg2++;
      t = *arg2;
      arg1 = arg1 + 2;
    }
    while ((*arg2) != 0);
  }
}
