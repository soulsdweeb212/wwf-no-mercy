#include "common.h"

void func_8001076C(u16 *arg0, s32 arg1)
{
  u16 *p = arg0;
  u32 i = 0;
  s32 mode = arg1 & 0xFF;
  u32 hi;
  u32 c;
  do
  {
    switch (mode)
    {
      case 0:
        c = (((u16) (*p)) >> 8) & 0xF8;
        break;
      case 1:
        c = (((u16) (*p)) >> 3) & 0xF8;
        break;
      case 2:
      default:
        c = ((*p) * 4) & 0xF8;
        break;
    }
    hi = c;
    if (c & 0xFFFF)
    {
      c += 7;
      c &= 0xFFFF;
      hi = (c >> 1) + 0x80;
      c >>= 2;
      c += 0xC0;
    }
    *p = c | (hi << 8);
    i++;
    p++;
  }
  while (i < 0x10);
}
