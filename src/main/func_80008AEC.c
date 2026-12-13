#include "common.h"

extern u8 D_80069661;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800084E0 */
extern u8 *func_800084E0(s32, s32);
#endif
#ifdef TARGET_PC
/* PC: arg0 is the address of the character, an s32 on the N64. */
s32 func_80008AEC(u8 *arg0, u8 *dst, s32 x, s32 y, s32 pitch, s32 flags)
#else
s32 func_80008AEC(s32 arg0, u8 *dst, s32 x, s32 y, s32 pitch, s32 flags)
#endif
{
  u8 sp[2];
  u8 *t1;
  s32 t0;
  s32 t3;
  s32 t5;
  s32 t7;
  s32 a1;
  s32 a2;
  s32 a3;
  u8 *row;
  s32 ret;
  t1 = func_800084E0(arg0, flags);
  if (t1 == 0)
  {
    return 4;
  }
  sp[1] = D_80069661;
  sp[0] = D_80069661 << 4;
  t7 = (-((flags & 2) != 0)) | 1;
  if (flags & 0x8000)
  {
    t3 = 0;
    if ((flags & 4) == 0)
    {
      t3 = t1[0];
      t5 = t1[1];
      if (t5 < t3)
      {
        return 6;
      }
    }
    else
    {
      t5 = 0x17;
    }
    t1 += 3;
    t0 = 1;
    do
    {
      a3 = t3;
      row = dst + ((pitch * (y + t0)) / 2);
      a2 = 0;
      a1 = (((t1[0] << 16) + (t1[1] << 8)) + t1[2]) << t3;
      if (t3 < t5)
      {
        do
        {
          if (!(a1 & 0x800000))
          {
            row[(x + a2) >> 1] |= sp[(x + a2) & 1];
          }
          a2 += t7;
          a3++;
          a1 <<= 1;
        }
        while (a3 < t5);
      }
      t0++;
      t1 += 3;
    }
    while (t0 < 0x17);
    ret = t5 - t3;
  }
  else
  {
    t3 = 1;
    if ((flags & 4) == 0)
    {
      t3 = t1[1] >> 4;
      t5 = t1[1] & 0xF;
      if (t5 < t3)
      {
        return 4;
      }
    }
    else
    {
      t5 = 0xE;
    }
    t1 += 2;
    t0 = 0;
    do
    {
      a3 = t3;
      row = dst + ((pitch * (y + t0)) / 2);
      a2 = 0;
      a1 = ((t1[0] << 8) + t1[1]) << t3;
      if (t3 < t5)
      {
        do
        {
          if (!(a1 & 0x8000))
          {
            row[(x + a2) >> 1] |= sp[(x + a2) & 1];
          }
          a2 += t7;
          a3++;
          a1 <<= 1;
        }
        while (a3 < t5);
      }
      t0++;
      t1 += 2;
    }
    while (t0 < 0xE);
    ret = t5 - t3;
    if (flags & 0x4000)
    {
      t3 = 1;
      t5 = 8;
      ;
    }
  }
  return (t5 - t3) + 1;
}
