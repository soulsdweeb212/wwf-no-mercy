#include "common.h"

extern u32 func_8002FC40(s32, s32, void *);
extern int func_80036CD0(s32, int, int);
extern int func_80037290(int, u8 *);
extern int func_80037394();
extern int func_80037400();
extern u8 func_80037430(u16);
extern s32 D_80054AE0;
extern u8 D_800A8758;
extern u8 D_800A9C30[];
extern s32 D_800A9C6C;
u32 func_8002F820(s32 arg0, s32 arg1, u8 arg2)
{
  s32 sp10[2];
  volatile s32 sp18;
  volatile s32 sp1C;
  unsigned int new_var;
  s32 one;
  s32 i;
  s32 n = 2;
  u8 *p;
  u32 r;
  u16 t;
  func_80037394();
  new_var = 0xD;
  one = 1;
  sp1C = arg2 * 8;
  do
  {
    p = D_800A9C30;
    if ((D_800A8758 != new_var) || (D_80054AE0 != arg1))
    {
      D_800A8758 = new_var;
      D_80054AE0 = arg1;
      for (i = 0; i < arg1; i++)
      {
        *(p++) = 0;
      }

      D_800A9C6C = one;
      p[0] = 3;
      p[1] = one;
      p[2] = new_var;
      p[5] = 0;
      p[6] = 0xFE;
    }
    else
    {
      p = D_800A9C30 + arg1;
    }
    t = *((u16 *) (((u8 *) (&sp1C)) + 2));
    p[3] = arg2;
    p[4] = func_80037430(t);
    func_80037290(1, D_800A9C30);
    func_80036CD0(arg0, 0, 1);
    func_80037290(0, D_800A9C30);
    func_80036CD0(arg0, 0, 1);
    r = (p[1] & 0xC0) >> 4;
    if (r == 0)
    {
      if (p[5] & 1)
      {
        r = func_8002FC40(arg0, arg1, sp10);
        if (r != 0)
        {
          break;
        }
        r = 4;
      }
    }
    else
    {
      r = 1;
    }
  }
  while ((r == 4) && ((n--) >= 0));
  func_80037400();
  return r;
}
