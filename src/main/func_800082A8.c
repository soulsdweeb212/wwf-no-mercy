#include "common.h"

extern u8 D_80067C60[];
s32 func_80007E40(u8 c, s32 unused);
u8 *func_80007E7C(u8 *dst, u8 *src, s32 n);
/* func_800082A8 - name: writeBits(value, bitCount, buf, bitPos)
 *
 * The other way of readBits (func_80008350): ORs value's low bitCount bits into the bit stream buf at bit *bitPos,
 * and moves *bitPos on. The bytes must be clear there first (it only sets bits); callers clear the buffer with bzero.
 */
void func_800082A8(s32 arg0, s32 arg1, u8 *arg2, s32 *arg3)
{
  s32 t;
  s32 t0;
  u32 a;
  u8 *p;
  t = *arg3;
  t0 = t;
  if (t < 0)
  {
    t0 = t + 7;
  }
  a = arg0 & ((1 << arg1) - 1);
  a <<= t & 7;
  p = arg2 + (t0 >> 3);
  if (a & 0xFF)
  {
    p[0] |= a;
  }
  if (a & 0xFF00)
  {
    if (t0 || t)
    {
      p[1] |= a >> 8;
    }
    else
    {
      p[1] |= a >> 8;
    }
  }
  if (a & 0xFF0000)
  {
    p[2] |= a >> 16;
  }
  if (a & 0xFF000000)
  {
    p[3] |= a >> 24;
  }
  *arg3 += arg1;
}
