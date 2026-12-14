#include "common.h"

typedef struct PS
{
  char pad0[4];
  s32 f4;
  s32 f8;
  u16 fC;
  u16 fE;
  char pad10[0x14];
  s32 f24;
  char pad28[0x20];
  s32 f48;
  char pad4C[0x1C];
  f32 f68;
  char pad6C[0x10];
  f32 f7C;
  char pad80[0x1C];
  s32 f9C;
  f32 fA0;
} PS;
typedef struct Q
{
  char pad0[8];
  s32 f8;
  char padC[0x44 - 0xC];
  f32 f44;
  f32 f48;
  f32 f4C;
} Q;
typedef struct W
{
  char pad0[0x14];
  s32 f14;
  s32 f18;
  char pad1C[0x68 - 0x1C];
  u32 f68;
  char pad6C[0x82 - 0x6C];
  u16 f82;
  char pad84[0x120 - 0x84];
  f32 f120;
  f32 f124;
  f32 f128;
} W;
typedef struct W358
{
  char pad0[0x80];
  u16 f80;
  char pad82[0x358 - 0x82];
} W358;
#ifdef TARGET_PC
/* PC: these names are inside the records at D_8016AE10. Variables of their own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through the records. */
extern u8 D_8016AE10[];
#define D_8016B28C (*(f32 *)(D_8016AE10 + 0x47C))
#define D_8016B294 (*(f32 *)(D_8016AE10 + 0x484))
#else
extern f32 D_8016B28C;
extern f32 D_8016B294;
#endif
extern f64 D_801506A8;
extern f64 D_801506C8;
extern f64 D_801506D0;
extern f64 D_801506D8;
#ifdef TARGET_PC
/* PC: D_8016B248 is inside the records at D_8016AE10. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through the records. */
#define D_8016B248 (*(Q *)(D_8016AE10 + 0x438))
#else
extern Q D_8016B248;
#endif
extern PS *D_8015A6F0;
extern W *D_8016B8E8;
extern W358 *D_8016B8EC;
f32 func_8012DDD8(f32, f32, s32);
f32 func_8012E0F0(f32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012ED0C */
f32 func_8012ED0C(f32, f32);
#endif
s32 func_8012E040(s32);
s32 func_800FD934(void);
void func_800FCEB4(s32);
void func_8010C58C(void)
{
  s32 s0;
  f32 fs0;
  f32 fs1;
  u32 a0;
  Q *S;
  PS *p;
  PS *q;
  S = &D_8016B248;
  s0 = 4;
  if (func_8012DDD8(D_8016B28C, D_8016B294, 0) > 0.0)
  {
    s0 = 1;
    if (func_8012E0F0(D_8016B294) > D_801506A8)
    {
      s0 = 0x40;
    }
  }
  switch (D_8015A6F0->f4)
  {
    case 0:
      D_8015A6F0->f9C = 0;
      D_8015A6F0->fA0 = 0;
    case 1:
      switch (D_8015A6F0->f24)
      {
        case 0x2A:
        case 1:
        case 0x30:
        case 0x31:
          if (S->f8 != -1)
            break;
          if ((u32)(D_8016B8E8->f14 - 0x9E) < 2)
            D_8015A6F0->fA0 += 1.0f;
          fs0 = S->f44 - D_8016B8E8->f120;
          fs1 = S->f4C - D_8016B8E8->f128;
          if ((func_8012ED0C(fs0, fs1) < D_801506C8) && (D_8016B8E8->f82 & s0))
          {
            D_8015A6F0->f4 += 1;
            return;
          }
          if (func_8012E0F0(fs0) > D_801506D0)
          {
            if (fs0 < 0.0f)
              D_8015A6F0->fC |= 0x200;
            else
              D_8015A6F0->fC |= 0x100;
          }
          if (func_8012E0F0(fs1) > D_801506D8)
          {
            if (fs1 < 0.0f)
              D_8015A6F0->fC |= 0x400;
            else
              D_8015A6F0->fC |= 0x800;
          }
          p = D_8015A6F0;
          p->fE = 8;
          a0 = D_8016B8E8->f68;
          if (a0 < 0x64)
          {
            if (!(D_8016B8EC[a0].f80 & 0x18))
              break;
            if (p->f9C != 0)
              break;
            if (p->fA0 > 40.0f)
              p->f4 = 3;
            else
            {
              p->f9C = 1;
              p->fC |= 4;
            }
          }
          return;
      }
      break;
    case 2:
      p = D_8015A6F0;
      if (p->f24 != 1 || S->f8 != -1)
        break;
      p->fE = 2;
      p->fC = 2;
      if (func_8012E040(500))
        break;
      return;
    case 3:
      q = D_8015A6F0;
      if (q->f48 != 0xF)
        break;
      if (q->f68 > q->f7C)
        D_8015A6F0->fC = func_800FD934();
      else
        q->f4 += 1;
      return;
    case 4:
      D_8015A6F0->fC = 0x10;
      D_8015A6F0->f4 += 1;
      return;
    case 5:
      if (D_8016B8E8->f14 != 0x38)
        break;
      if (D_8016B8E8->f18 < 4)
        D_8015A6F0->fC = 0x10;
      return;
  }
  func_800FCEB4(0);
}
