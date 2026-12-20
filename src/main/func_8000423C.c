#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares the flash page buffers D_80062CA8 and D_80062DA8 */
extern u16 D_80062CA8;
extern u32 D_80062CB0[2];
extern s16 D_80062CC4;
extern s16 D_80062CC6;
extern s16 D_80062DA8[];
extern s16 D_80062DAA;
#endif
extern s16 D_80062FF0[];
s32 func_80004148(s32);
void func_80003F18(s16);
void func_80003F24(s16);
void func_80003F30(s16);
/* func_8000423C - name: flashFindChunks()
 *
 * After a header is open (D_80062CA8): sets the flash's page cursors from it (func_80003F18 with the first chunk's
 * page at +0x1C; func_80003F24 and func_80003F30 with the header's own page at +0x1E and the page after it), marks
 * all 0x140 entries of D_80062FF0 free (-1), and, unless the save counter is 0 or 1 (a flash that func_80004CE4 has
 * just made new), follows the chunks' links back from the last chunk's page (the header's +0): reads each page
 * (func_80004148) and notes in D_80062FF0[chunk number] which page holds that chunk. It stops at a page that is no
 * chunk (a number with any of bits 12 to 15 set), at a page that links to itself, or when a read fails. Returns the
 * last read's result (-1 when it read none).
 *
 * Terms:
 *   chunk          0x78 bytes of the save image (D_80062C20, D_80062C24 bytes), kept in one page behind an 8-byte
 *                  head: +0 the link, +2 the chunk's number, +4 the checksum.
 *   header page    the page whose number (+2) is 0x4000: +0 the last chunk's page, +8 the save counter (a u64),
 *                  +0x10 and +0x20 the game's two marks (the 8 bytes of D_80043630 and of D_80043638), +0x18 the
 *                  magic number 0x80721, +0x1C the first chunk's page, +0x1E the header's own page, +0x28 the count
 *                  of chunks.
 *   page cursors   D_80062FE4, D_80062FE6 and D_80062FE8, from which flashTakeNextPage (func_80003F84) and
 *                  flashNextSectorStart (func_80003F3C) hand out the next page to write.
 *
 * Worth knowing:
 *   - It reads the u64 save counter as two words, the high one first: it walks the chain when the high word is not
 *     0, or when the low word is 2 or more.
 *   - A page whose read failed is still looked at (its bytes as read) before the walk stops.
 *   - D_80062FF0 keeps the first page found for each chunk: newer copies lie nearer the end of the chain (inferred).
 */
#ifdef TARGET_PC
/* PC: the header and the page read are port_decls.h's FlashPage records; the save counter's halves are read by name
 * (FlashSaveCounter), where the N64 reads the u64 as two u32s, the high half first. */
s32 func_8000423C(void)
{
  s32 ret = -1;
  FlashSaveCounter *counter = &D_80062CA8.data.header.saveCount;
  u32 i;
  u16 cur;
  s16 s;
  func_80003F18(D_80062CA8.data.header.firstPage);
  func_80003F24(D_80062CA8.data.header.headerPage);
  func_80003F30(D_80062CA8.data.header.headerPage + 1);
  for (i = 0; i < 0x140; i++)
  {
    D_80062FF0[i] = -1;
  }

  /* A counter of 0 or 1: nothing saved on this flash yet, so there are no chunks to find. */
  if (counter->high != 0 || counter->low >= 2)
  {
    cur = D_80062CA8.link;
    do
    {
      s = cur;
      ret = func_80004148(s);
      if (D_80062DA8.number & 0xF000)
      {
        break;
      }
      if (D_80062DA8.link == s)
      {
        break;
      }
      if (D_80062FF0[D_80062DA8.number] < 0)
      {
        D_80062FF0[D_80062DA8.number] = cur;
      }
      cur = D_80062DA8.link;
    }
    while (ret == 0);
  }
  return ret;
}
#else
s32 func_8000423C(void)
{
  s32 ret = -1;
  u32 *p = D_80062CB0;
  u32 i;
  u16 cur;
  s16 s;
  func_80003F18(D_80062CC4);
  func_80003F24(D_80062CC6);
  func_80003F30(D_80062CC6 + 1);
  for (i = 0; i < 0x140; i++)
  {
    D_80062FF0[i] = -1;
  }

  if ((i = p[0] != 0) || ((p[0] == 0) && (p[1] >= 2)))
  {
    cur = D_80062CA8;
    do
    {
      s = cur;
      ret = func_80004148(s);
      if (D_80062DAA & 0xF000)
      {
        break;
      }
      if (D_80062DA8[0] == s)
      {
        break;
      }
      if (D_80062FF0[D_80062DAA] < 0)
      {
        D_80062FF0[D_80062DAA] = cur;
      }
      cur = D_80062DA8[0];
    }
    while (ret == 0);
  }
  return ret;
}
#endif
