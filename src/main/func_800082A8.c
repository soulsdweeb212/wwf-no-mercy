#include "common.h"

extern u8 D_80067C60[];
s32 func_80007E40(u8 c, s32 unused);
u8 *func_80007E7C(u8 *dst, u8 *src, s32 n);
/* func_800082A8 - name: writeBits(value, bitCount, buf, bitPos)
 *
 * The other way of readBits (func_80008350): ORs value's low bitCount bits into the bit stream buf at bit *bitPos,
 * and moves *bitPos on. The bytes must be clear there first (it only sets bits); callers clear the buffer with bzero.
 */
#ifdef TARGET_PC
/* PC: port_decls.h declares the buffer void *, because each caller passes a record of its own. The N64 text's two
 * branches for the second byte do the same. */
void func_800082A8(s32 value, s32 bitCount, void *buf, s32 *bitPos) {
    s32 firstBit = *bitPos;
    u32 bits;
    u8 *bytes;

    bits = value & ((1 << bitCount) - 1);
    bits <<= firstBit & 7;
    bytes = (u8 *)buf + firstBit / 8;
    if (bits & 0xFF) {
        bytes[0] |= bits;
    }
    if (bits & 0xFF00) {
        bytes[1] |= bits >> 8;
    }
    if (bits & 0xFF0000) {
        bytes[2] |= bits >> 16;
    }
    if (bits & 0xFF000000) {
        bytes[3] |= bits >> 24;
    }
    *bitPos += bitCount;
}
#else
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
#endif
