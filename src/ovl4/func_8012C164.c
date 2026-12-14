#include "common.h"

typedef struct T2C
{
  char pad0[0x14];
  s32 u14;
  char pad18[0x8A - 0x18];
  u16 u8A;
  u16 u8C;
  char pad8E[0xA4 - 0x8E];
  s16 uA4;
  char padA6[0x2EF - 0xA6];
  u8 u2EF;
  char pad2F0;
  u8 u2F1;
} T2C;
typedef struct T0
{
  char pad[0x2C];
  SLOT_OF(T2C) p;
} T0;
extern s32 D_8014D3C0[];
extern void func_8012C244();

void func_8012C164(T0 *arg0)
{
  T2C *t = SLOT_PTR(T2C, arg0->p);
  s32 a1;
  s32 a2;
  s32 a3;
  if (!(t->u8C & 0x200))
  {
    a3 = D_8014D3C0[t->u14];
    a1 = -1;
    if (a3 < 0)
    {
      a1 = t->u14 - 1;
    }
    if (a3 & 0x40000000)
    {
      a1 = t->u14 + 1;
    }
    a2 = (-((a3 & 0x20000000) == 0)) | 3;
    if (a3 & 0x10000000)
    {
      a2 = 1;
    }
    if (a3 & 0x04000000)
    {
      if (t->uA4 <= t->u2F1)
      {
        a2 = 1;
      }
      else
      {
        u16 v = t->u2EF;
        a2 = 3;
        if (((u32)(v - 0x14) < 0x1C) || (u8)v == 2)
        {
          t->u8A |= 0x6000;
        }
      }
    }
    func_8012C244(arg0, a1, a2, a3);
  }
}
