#include "common.h"

/* identical to func_800079D8 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
/* func_80010800 - name: paletteToIA16(pal, channel)
 *
 * Turns a 16-colour palette from RGBA16 into IA16, in place: one colour channel of each entry becomes its brightness,
 * and the brighter an entry, the more solid it is. channel picks the channel: 0 red, 1 green, any other value blue.
 *
 * Terms:
 *   palette  a colour table that a texture's texels are numbers into; here 16 entries of 2 bytes.
 *   RGBA16   a 2-byte colour: 5 bits each of red, green and blue, and 1 bit of alpha.
 *   IA16     a 2-byte grey: one byte of intensity (brightness) and one of alpha (how solid: 0 see-through, 255
 *            solid). A picture with an IA16 palette can be given any colour when it is drawn.
 *
 * For each entry, with c the channel's 5 bits times 8:
 *
 *     entry = c ? (c + 7) << 8 | (255 - (255 - c) * (255 - c) / 256) : 0
 *
 * so an entry whose channel is 0 becomes black and fully see-through.
 * Callers: func_80023E9C (setUpEffects, channel 1 on each effect picture), and func_800DC6A4 and func_800DC75C
 * (overlay 4).
 */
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
