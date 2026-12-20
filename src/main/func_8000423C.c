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
