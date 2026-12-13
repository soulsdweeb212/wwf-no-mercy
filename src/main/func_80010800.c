#include "common.h"

/* identical to func_800079D8 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
/* func_80010800: turns a 16-entry RGBA16 palette into IA16, in place. Suggested name: paletteToIA16(pal, channel).
 * One channel (arg1 0 red, 1 green, 2 or any other value blue) gives the intensity, the channel's 5 bits times 8,
 * plus 7; the alpha rises with it (255 - (255 - c)^2 / 256, c the channel times 8). An entry whose channel is 0
 * becomes 0: black and fully transparent.
 *
 *     c = channel << 3;  entry = c ? (c + 7) << 8 | (255 - (255 - c) * (255 - c) / 256) : 0;
 *
 * func_80023E9C calls it with 1 on each effect sprite's palette; func_800DC6A4 and func_800DC75C (overlay 4) call it
 * too. */
void func_80010800(u16 *arg0, s32 arg1)
{
  u16 *p = arg0;
  u32 i = 0;
  s32 mode = arg1 & 0xFF;
  s32 hi;
  s32 c;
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
      hi = c + 7;
      c = (0xFF - c) * (0xFF - c);
      c = 0xFF - ((u32)(c & 0xFFFF) >> 8);
    }
    c |= hi << 8;
    *p = c;
    i++;
    p++;
  }
  while (i < 0x10);
}
