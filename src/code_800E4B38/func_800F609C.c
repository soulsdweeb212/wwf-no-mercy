#include "common.h"

typedef struct 
{
  u8 pad[0x82];
  u16 f82;
  u8 pad1[16];
  u16 f94;
  u8 pad2[0x358 - 0x96];
} S358;
extern S358 *D_8016B8E8;
extern S358 *D_8016B8EC;
s32 func_800FCB5C(void);
typedef struct 
{
  u8 pad[0x40];
  s16 f40;
  s16 f42;
  s32 pad44;
  s32 f48;
  s16 f4C;
} S4C;
extern S4C *D_8015A6F0;
extern s8 D_80159510;
extern s8 D_80159624;
extern s8 D_8015A6F4;
extern s8 D_80162A78;
s32 func_800F64AC(void);
extern s32 D_800A9950;
s32 func_800F609C(s32 a0, s32 a1, s32 a2)
{
  s32 r;
  s32 t;
  unsigned int new_var;
  u16 v;
  v = D_8016B8E8->f82;
  t = v & a0;
  if (t & 1)
  {
    return 2;
  }
  r = 1;
  if (D_800A9950 & 0x4000)
  {
    if ((v & 4) && (a0 & 4))
    {
      if (D_8015A6F0->f42 == a2)
      {
        r = 3;
      }
      else
        if (D_8015A6F0->f40 == a1)
      {
        r = 4;
      }
    }
  }
  else
    if (!(a0 & 1))
  {
    if (t & 4)
    {
      if (D_8015A6F0->f42 != a2)
      {
        new_var = D_8015A6F0->f40 == a1;
        r = new_var;
      }
    }
    else
    {
      r = 0;
    }
  }
  if (D_8015A6F0)
  {
    return r;
  }
  else
  {
    return r;
  }
}
