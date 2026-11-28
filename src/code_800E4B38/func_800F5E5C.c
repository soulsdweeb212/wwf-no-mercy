#include "common.h"

typedef struct 
{
  u8 pad0[0x14];
  s32 unk14;
  u8 pad18[0x60 - 0x18];
  s32 unk60;
  u8 pad64[0x80 - 0x64];
  u16 unk80;
  u16 unk82;
  u8 pad84[0x9E - 0x84];
  s16 unk9E;
  s16 unkA0;
  u8 padA2[0xAA - 0xA2];
  s16 unkAA;
  u8 padAC[0x358 - 0xAC];
} W;
typedef struct 
{
  u8 pad0[0x52];
  s16 unk52;
  s16 unk54;
  u8 pad56[0x68 - 0x56];
  f32 unk68;
} D;
void func_800F559C(void);
s32 func_800F609C(s32, s32, s32);
void func_800FCEB4(s32);
extern s32 D_800A9950;
extern f64 D_8014F058;
extern W *D_80159618;
extern D *D_8015A6F0;
extern W *D_8016B8E8;
extern W *D_8016B8EC;
s32 func_800F5E5C(void)
{
  W *w;
  s32 i;
  s32 idx;
  idx = 0;
  if (D_80159618->unk80 & 0xC0)
  {
    w = D_8016B8EC;
    for (i = 0; i < 4; i++, w++)
    {
      if (((w->unkA0 != (-1)) && (w->unk9E != D_8016B8E8->unk9E)) && (w->unk9E != D_80159618->unk9E))
      {
        idx = i;
        break;
      }
    }

    w = &D_8016B8EC[idx];
    if ((D_80159618->unkAA < 0x40) || (w->unkAA < 0x40))
    {
      if (D_80159618->unk80 & 0x80)
      {
        if ((D_80159618->unk14 == 0x80) || (D_80159618->unk14 == 0x82))
        {
          return 0;
        }
        func_800F559C();
        return 1;
      }
      switch (func_800F609C(D_80159618->unk82, D_8015A6F0->unk52, D_8015A6F0->unk54))
      {
        case 1:
          if (D_8014F058 < D_8015A6F0->unk68)
        {
          func_800FCEB4(0x44);
        }
        else
        {
          func_800FCEB4(6);
        }
          return 1;

        case 2:
          func_800FCEB4(0x28);
          return 1;

        case 3:
          if (D_80159618->unk82 & 1)
        {
          if (D_8016B8E8->unk82 & 4)
          {
            func_800FCEB4(0x22);
          }
          else
          {
            func_800FCEB4(0x21);
          }
          return 1;
        }
          if (!(D_800A9950 & 0x4000))
        {
          return 0;
        }
          if (!(D_80159618->unk82 & 4))
        {
          return 0;
        }
          if (D_8016B8E8->unk82 & 1)
        {
          func_800FCEB4(0x24);
        }
        else
          if (D_8016B8E8->unk82 & 2)
        {
          if (((s16) (D_8015A6F0->unk54 ^ 2)) == D_8016B8E8->unk60)
          {
            func_800FCEB4(0x21);
          }
          else
          {
            func_800FCEB4(0x23);
          }
        }
        else
        {
          func_800FCEB4(0x22);
        }
          return 1;

        case 0:

        case 4:

        default:
          return 0;

      }

    }
  }
  return 0;
}
