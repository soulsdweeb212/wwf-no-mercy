#include "common.h"

/* Unpacks a compressed resource (LZSS with a 4 KiB window) from arg0 into dst. arg0 starts with the unpacked size,
 * a word, then the packed stream: a flag byte, then 8 items, one per flag bit from bit 0 up. A set bit is one byte
 * copied as it is; a clear bit is two bytes, a 12-bit place in the window and a 4-bit length, that repeat 3 to 18
 * earlier bytes. The window starts 0x12 bytes before its end, as in the classic LZSS, and places before the start of
 * the output read as zeros. It clears the first 0x1000 bytes of dst (fewer when the resource is smaller) before it
 * starts. */
void func_80003D64(int *arg0, u8 *dst)
{
#ifdef TARGET_PC
  int len = READ_BE32(arg0); /* PC: the unpacked size, a big-endian word as the ROM has it */
#else
  int len = *arg0;
#endif
  u8 *src = ((u8 *) arg0) + 4;
  int pos = 0x1000;
  u16 flags;
  int k;
  int i;
  int t;
  volatile int pad;
  if (len < 0x1000)
  {
    pos = len;
  }
  flags = 0;
  if (pos > 0)
  {
    i = 0;
    do
    {
      dst[i] = 0;
      i++;
    }
    while (i < pos);
    flags = 0;
  }
  pos = 0;
  if (len > 0)
  {
    do
    {
      int off;
      int lo;
      if (!((flags >>= 1) & 0x100))
      {
        flags = (*(src++)) | 0xFF00;
      }
      if (flags & 1)
      {
        dst[pos] = *(src++);
        pos++;
      }
      else
      {
        lo = *(src++);
        t = *src;
        off = lo | ((t & 0xF0) << 4);
        t = (t & 0xF) + 2;
        off = off + 0x12;
        off = (off & 0xFFF) - (pos & 0xFFF);
        src++;
        if (off >= 0)
        {
          off -= 0x1000;
        }
        k = 0;
        if (k <= t)
        {
          do
          {
            int q = pos + off;
            if (q >= 0)
            {
              dst[pos] = dst[q];
            }
            else
            {
              dst[pos] = 0;
            }
            pos++;
            k++;
          } while (k <= t);
        }
      }
    }
    while (pos < len);
  }
}
