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
#ifdef TARGET_PC
        /* PC: the palette stays in the N64's byte order (LibUltraShip's renderer reads it big-endian), so its entries
         * are read and written big-endian. Adapted from the Revenge decompilation's function at 0x800079D8. */
        c = (((u16) READ_BE16(p)) >> 8) & 0xF8;
#else
        c = (((u16) (*p)) >> 8) & 0xF8;
#endif
        break;
      case 1:
#ifdef TARGET_PC
        c = (((u16) READ_BE16(p)) >> 3) & 0xF8;
#else
        c = (((u16) (*p)) >> 3) & 0xF8;
#endif
        break;
      case 2:
      default:
#ifdef TARGET_PC
        c = (READ_BE16(p) * 4) & 0xF8;
#else
        c = ((*p) * 4) & 0xF8;
#endif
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
#ifdef TARGET_PC
    WRITE_BE16(p, c);
#else
    *p = c;
#endif
    i++;
    p++;
  }
  while (i < 0x10);
}
