#include "common.h"

typedef struct 
{
  char p0[0x4C];
  s32 f4C;
  s32 f50;
} D;
typedef struct 
{
  char p0[0x47];
  u8 f47;
  char p48;
  u8 f49;
} E;
extern u8 D_80054A80[];
extern u8 D_80054AB0[];
extern s32 func_80036600(void *, void *, s32);
extern void bcopy(void *, void *, s32);
extern s32 func_80038DD0(D *, u8 *);
extern s32 func_80038EF0(D *, s32);
extern s32 func_80039010(D *, s32, s32, void *, s32);
s32 func_800391F0(D *arg0, E *arg1, u8 *arg2)
{
  u8 sp18[0x60];
  u8 sp78[0x20];
  s32 s0;
  s32 i;
  s32 sum;
  s32 n;
  s0 = func_80038DD0(arg0, arg2);
  if (s0 == 0xD)
  {
    s0 = func_80038DD0(arg0, arg2);
    if (s0 == 0xD)
    {
      return 4;
    }
  }
  if (s0 != 0)
  {
    return s0;
  }
  if (!(arg2[0] & 1))
  {
    s0 = func_80038EF0(arg0, 1);
    if (s0 != 0)
    {
      return s0;
    }
  }
  s0 = func_80039010(arg0, 0, 0x100, sp18, 0x60);
  if (s0 != 0)
  {
    return s0;
  }
  s0 = func_80038DD0(arg0, arg2);
  if (s0 == 0xD)
  {
    s0 = 4;
  }
  if (s0 != 0)
  {
    return s0;
  }
  if (!(arg2[0] & 8))
  {
    return 4;
  }
  if (func_80036600(D_80054A80, sp18 + 4, 0x30) != 0)
  {
    for (i = 0x1F; i >= 0; i--)
    {
      sp78[i] = 0;
    }
    s0 = func_80039010(arg0, 1, 0x6000, sp78, 0x20);
    if (s0 != 0)
    {
      return s0;
    }
    func_80039010(arg0, 0, 0x100, sp18, n = 0x60);
    s0 = func_80039010(arg0, 0, 0x100, sp18, n);
    if (s0 != 0)
    {
      return s0;
    }
    s0 = func_80038DD0(arg0, arg2);
    if (s0 == 0xD)
    {
      s0 = 4;
    }
    if (s0 != 0)
    {
      return s0;
    }
    if (func_80036600(D_80054A80, sp18 + 4, 0x30) != 0)
    {
      return 4;
    }
  }
  sum = 0;
  i = 0x34;
  do
  {
    sum += sp18[i];
    i++;
  }
  while (i < 0x4E);
  if (((sum + 0x19) & 0xFF) != 0)
  {
    return 4;
  }
  bcopy(sp18, arg1, 0x50);
  do {
    if (arg1->f47 < 0x14)
    {
      arg0->f4C = D_80054AB0[arg1->f47];
    }
    arg0->f50 = arg1->f49;
    i = s0;
  } while (0);
  return i;
}
