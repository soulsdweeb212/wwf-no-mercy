#include "common.h"

extern s32 D_800A8448;
extern s32 D_800A8454;
s32 func_8003D530(void *, s32, s32);
s32 func_8003D590(void *, s32, s32 *);
s32 func_8003D700();
s32 func_80036B60(void *, void *, s32);
s32 func_80036CD0(void *, void *, s32);
s32 func_80037920(void *, u64, u64, void *, void *);
s32 func_80030220(s32 arg0)
{
  u8 sp20[0x20];
  s32 *new_var2;
  u8 sp40[0x18];
  s32 sp58;
  s32 sp5C;
  s32 *new_var;
  s32 *p;
  func_8003D530(&D_800A8448, D_800A8454 | 0x10000, arg0 | 0x4B000000);
  p = &D_800A8448;
  func_8003D530(p, D_800A8454 | 0x10000, 0x78000000);
  func_80036B60(sp40, &sp58, 1);
  ;
  do
  {
    func_80037920(sp20, 0x8F0D1, 0, sp40, &sp58);
    func_80036CD0(sp40, &sp58, 1);
    new_var2 = p;
    func_8003D590(new_var2, D_800A8454, &sp5C);
  }
  while (2 & sp5C);
  new_var = &sp5C;
  func_8003D590(new_var2, D_800A8454, new_var);
  func_8003D700();
  if ((((sp5C & 0xFF) == 8) | ((sp5C & 0xFF) == 0x48)) || (sp5C & 8))
  {
    return 0;
  }
  return -1;
}
