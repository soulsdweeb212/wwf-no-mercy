#include "common.h"

void func_800E1448(void);
extern s16 D_80154632;
extern s16 D_80154634;
void func_800DDA6C(s16);
void func_800E1454(s16 arg0, s16 arg1);
void func_800E1540(u8 *arg0, s32 arg1, s32 arg2, s32 arg3)
{
  s32 w = 1 << arg0[6];
  s32 h = 1 << arg0[7];
  unsigned int pad;
  s32 mask;
  s32 val;
  mask = arg1 > w;
  val = mask;
  if ((arg1 < 0) || val)
  {
    return;
  }
  if ((arg2 < 0) || (arg2 > h))
  {
    return;
  }
#ifdef TARGET_PC
  /* PC: a texture stays in the N64's byte order, its 8-byte header too. */
  if (READ_BE16(arg0 + 2) == 0x100)
#else
  if ((*((u16 *) (arg0 + 2))) == 0x100)
#endif
  {
    do
    {
    }
    while (0);
    return;
  }
  arg0 = arg0 - (-8);
  mask = 0xF;
  arg3 &= 0xF;
  arg0 += ((arg2 * w) + arg1) / 2;
  val = arg3;
  if (!(arg1 & 1))
  {
    mask = 0xF0;
    val = 4;
    val = arg3 << val;
  }
  *arg0 = ((*arg0) & (~mask)) | val;
}

s32 func_800E15E0(u8 *arg0, s32 arg1, s32 arg2);
