#include "common.h"

typedef struct 
{
  u8 pad[0x20];
  s32 unk20;
} U310;
typedef struct P
{
  u8 pad0[0x78];
  s32 unk78;
  u16 unk7C;
  u16 pad7E;
  u16 unk80;
  u16 unk82;
  u8 pad84[0x8C - 0x84];
  u16 unk8C;
  u8 pad8E[0xA2 - 0x8E];
  s16 unkA2;
  s16 unkA4;
  u8 padA6[0xCC - 0xA6];
  u16 unkCC;
  u8 padCE[0xF0 - 0xCE];
  u8 unkF0;
  u8 padF1[0x2EE - 0xF1];
  u8 unk2EE;
  u8 pad2EF[0x2F8 - 0x2EF];
  u8 unk2F8;
  u8 pad2F9[0x2FD - 0x2F9];
  u8 unk2FD;
  u8 pad2FE[0x310 - 0x2FE];
  U310 *unk310;
} P;
typedef struct 
{
  u8 pad0[0x2C];
  P *unk2C;
  P *unk30;
} Obj;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800ED5AC, func_800EE1E4, func_8012C9B0 and func_8012CA7C */
s32 func_800ED5AC(Obj *);
void func_800EE1E4(P *);
void func_8012C9B0(P *, P *, s32, f32, s32, s32);
void func_8012CA7C(P *, P *, s32, s32);
#endif
void func_8012F660(Obj *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 and func_80130878 */
void func_8012F848(P *, s32, s32);
s32 func_80130878(P *, s32);
#endif
void func_8014291C(P *, P *, s32);
void func_80142AE4(P *, P *);
void func_800E8F1C(Obj *a)
{
  s32 flags;
  u16 saved;
  u16 new_var;
  if (func_800ED5AC(a))
  {
    return;
  }
  if (!(a->unk2C->unk78 & 0x100))
  {
    if (a->unk2C->unk78 & 0x600)
    {
      if (a->unk2C->unk2EE == 1)
      {
        a->unk2C->unk82 &= 0xF800;
        a->unk2C->unk82 |= 1;
      }
      if (a->unk2C->unk2EE == 3)
      {
        a->unk2C->unk82 &= 0xF800;
        a->unk2C->unk82 |= 2;
      }
      if (a->unk2C->unk2EE == 2)
      {
        a->unk2C->unk82 &= 0xF800;
        a->unk2C->unk82 |= 4;
      }
      flags = 0x300;
      if (a->unk2C->unkCC & 1)
      {
        flags = 0xC00;
      }
      if (a->unk2C->unkA4 < a->unk2C->unk2FD)
      {
        new_var = a->unk2C->unk80;
        a->unk2C->unk82 &= 0xF800;
        a->unk2C->unk82 |= 1;
        saved = new_var;
        func_8012C9B0(a->unk2C, a->unk30, 0, 4.0f, flags, 0xFFFFE);
        a->unk2C->unk80 = saved;
      }
      else
      {
        func_8012C9B0(a->unk2C, a->unk30, 0, 6.0f, flags, 0xFFFFE);
      }
    }
    else
    {
      func_8012CA7C(a->unk2C, a->unk30, 0, 0);
    }
  }
  if (((!(a->unk30->unkF0 & 1)) && (a->unk2C->unkA4 == a->unk2C->unk2F8)) && (a->unk30->unkF0 & 2))
  {
    a->unk2C->unkF0 |= 1;
    func_8012F848(a->unk2C, func_80130878(a->unk30, 1), 1);
    return;
  }
  func_800EE1E4(a->unk2C);
  if ((a->unk2C->unkA2 == 1) && (a->unk2C->unk310->unk20 & 0x80000))
  {
    a->unk30->unk8C |= 0x400;
  }
  func_8014291C(a->unk2C, a->unk30, 0);
  func_80142AE4(a->unk2C, a->unk30);
  func_8012F660(a, 0x2480);
}
