#include "common.h"

extern s32 D_80053460;
extern u8 D_8008E6E0[];
extern u8 D_800A4020[];
extern u8 D_800A8448[];
extern s32 D_800A8454;
s32 func_80036B60(void *, void *, s32);
s32 func_80036CD0(void *, void *, s32);
s32 func_80036E00(void *, s32, s32);
s32 func_8002FA50(s32, s32, s32, u8 *);
s32 func_8002FC40(s32, s32, u8 *);
s32 func_8002EDA0(void *, void *, s32);
s32 func_8003D530(void *, s32, s32);
typedef struct 
{
  s32 a;
  s32 b;
  s32 c;
  s8 d;
} S590;
typedef struct 
{
  u8 pad[2];
  s8 f2;
  u8 pad2;
  s32 f4;
  s32 f8;
  s32 fC;
  s32 f10;
} S370;
void __osPiGetAccess(void);
s32 func_8002F590(S590 *arg0, u8 *arg1)
{
  u8 sp10[2];
  s32 v;
  int new_var;
  v = func_8002FC40(arg0->a, arg0->b, arg1);
  new_var = 0xF;
  if (v != 0)
  {
    return v;
  }
  if ((*arg1) & 1)
  {
    v = new_var;
    return v;
  }
  v = func_8002FA50(arg0->a, arg0->b, 0, sp10);
  if (v != 0)
  {
    return v;
  }
  arg0->d = sp10[0] & 7;
  if (sp10[0] & 0x40)
  {
    if (arg0->b)
    {
      return new_var;
    }
    else
    {
      return new_var;
    }
  }
  return (sp10[1] << 3) << 5;
}

s32 func_8002F9D0(u8 *arg0, u32 n);
void func_80030370(S370 *arg0, s8 arg1, s32 arg2, s32 arg3);
