#include "common.h"

typedef struct E
{
  char p0[8];
  s32 f8;
  char pC[8];
  s32 f14;
  char p18[0x68];
  u16 h80;
  u16 h82;
  char p84[0x10];
  u16 h94;
  u16 h96;
  char p98[6];
  s16 h9E;
  s16 hA0;
  char pA2[0x47];
  u8 bE9;
  char pEA[7];
  u8 bF1;
  char pF2[0x2E];
  char f120[0x238];
} E;
typedef struct 
{
  char p0[0x48];
  s32 f48;
  char p4C[0x14];
  f32 f60;
  char p64[0x1C];
  u8 b80;
  char p81;
  u16 h82;
} S;
void func_800F559C(void);
s32 func_800FCB5C(void);
s32 func_800FD694(E *, E *);
s32 func_8012E040(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EA74 */
f32 func_8012EA74(void *, void *);
#endif
extern s32 D_80097EC0;
extern f64 D_8014EF58;
extern f64 D_8014EF60;
extern f64 D_8014EF68;
extern f64 D_8014EF70;
extern f64 D_8014EF78;
extern E *D_80159618;
extern char D_80159674[];
extern S *D_8015A6F0;
extern E *D_8016B8E8;
extern E *D_8016B8EC;
extern E *D_8016B92C;
s32 func_800F4BAC(void)
{
  s32 idx;
  E *e;
  s32 i;
  int new_var2;
  s32 n;
  s32 neg;
  s32 m;
  f64 lim;
  if (D_80097EC0 & 0x1000)
  {
    if (((D_8016B8E8->bE9 & 0x10) && (!(D_80159618->bE9 & 0x10))) && (!(D_80159618->h82 & 1)))
    {
      func_800F559C();
      return 1;
    }
    if (D_8016B8E8->bE9 & 1)
    {
      idx = (s16) (D_8016B8E8->h9E ^ 1);
      e = &D_8016B8EC[idx];
      if (((((e->hA0 != (-1)) && (e->bE9 & 2)) && (e->bF1 & 2)) && (D_8016B8E8->f8 != idx)) && (new_var2 = !(D_8016B8E8->h96 & 0xC0)))
      {
        func_800F559C();
        return 1;
      }
    }
    if (!(D_8016B8E8->bE9 & 2))
    {
      return 0;
    }
    if (D_80159618->bE9 & 0x10)
    {
      return 0;
    }
    switch (D_8015A6F0->f48)
    {
      case 0xF:

      case 0x10:

      case 0x13:
        break;

      default:
        return 0;

    }

    func_800F559C();
    return 1;
  }
  if (((D_80097EC0 & 0x20000) && (D_80159618->bE9 & 2)) && (!(D_80159618->bF1 & 2)))
  {
    func_800F559C();
    return 1;
  }
  if (D_8016B8E8->h94 & 1)
  {
    e = D_8016B8EC;
    do { i = 0; } while (0);
    neg = -1;
    lim = D_8014EF58;
    for (; i < 4; i++, e++)
    {
      if (e->hA0 == neg)
      {
        continue;
      }
      if (e->h9E == D_8016B8E8->h9E)
      {
        continue;
      }
      if (e->h9E == D_80159618->h9E)
      {
        continue;
      }
      if (e->h94 & 1)
      {
        func_800F559C();
        return 1;
      }
      if (func_8012EA74(D_80159674, e->f120) < lim)
      {
        func_800F559C();
        return 1;
      }
    }

    return 0;
  }
  if (D_80159618->h94 & 1)
  {
    if (!(D_8016B8E8->h82 & 4))
    {
      func_800F559C();
      return 1;
    }
    if (D_8015A6F0->f60 > D_8014EF60)
    {
      func_800F559C();
      return 1;
    }
  }
  e = D_8016B8EC;
  do { i = 0; } while (0);
  m = -1;
  for (; i < 4; i++, e++)
  {
    if ((e->hA0 != m) && ((e->f14 == 0x80) || (e->f14 == 0x82)))
    {
      if (e->h9E == D_8016B8E8->h9E)
      {
        return 0;
      }
      if (e->h9E == D_80159618->h9E)
      {
        return 0;
      }
      if (e->h9E != D_8016B92C->h9E)
      {
        func_800F559C();
        return 1;
      }
      return 0;
    }
  }

  if (D_80097EC0 & 0xC000)
  {
    if (func_800FCB5C() && (!(D_80159618->h94 & 1)))
    {
      return 0;
    }
    if ((D_80097EC0 & 0x4000) && ((D_80159618->f14 == 0xA3) || (D_80159618->bF1 & 1)))
    {
      func_800F559C();
      return 1;
    }
    if (D_8015A6F0->b80 & 0x40)
    {
      if (D_8015A6F0->h82 & 2)
      {
        return 0;
      }
      if (D_80159618->h82 & 4)
      {
        func_800F559C();
        return 1;
      }
    }
  }
  n = 0;
  if (D_80097EC0 & 0x8C000)
  {
    e = D_8016B8EC;
    for (i = 0; i < 4; e++, i++)
    {
      if (((((e->hA0 != (-1)) && (e->h9E != D_8016B8E8->h9E)) && (e->h9E != D_80159618->h9E)) && (!(e->bE9 & 4))) && (!(e->h80 & 0xC0)))
      {
        if (((e->f14 != 0xA3) && (!(e->bF1 & 1))) && (func_8012EA74(D_80159674, e->f120) < D_8014EF68))
        {
          if (!func_800FD694(D_8016B8E8, e))
          {
            n = 0x3E8;
          }
          else
            if (e->f8 == D_8016B8E8->h9E)
          {
            n = 0x320;
          }
          else
          {
            n = 0x190;
          }
          switch (D_8015A6F0->f48)
          {
            case 0xF:

            case 0x10:

            case 0x13:
              n /= 2;
              break;

          }

        }
        if ((((func_8012EA74(D_80159674, e->f120) < D_8014EF70) && (D_8015A6F0->b80 & 0x40)) && (D_8016B8E8->h82 & 1)) && (e->h82 & 2))
        {
          n = 0x3E8;
          break;
        }
      }
      if ((unsigned int) n)
      {
        break;
      }
    }

    if ((D_8015A6F0->f60 > D_8014EF78) && func_8012E040(n))
    {
      func_800F559C();

      return 1;
    }
    return 0;
  }
  return 0;

}
