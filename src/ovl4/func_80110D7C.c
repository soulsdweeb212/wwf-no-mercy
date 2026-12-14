#include "common.h"

typedef struct Q
{
  char pad0[0x26];
  u16 unk26;
  u16 unk28;
} Q;
typedef struct V3
{
  s32 x;
  s32 y;
  s32 z;
} V3;
typedef struct O
{
  char pad0[0x18];
  s32 unk18;
  char pad1C[0x54];
  s32 unk70;
  s32 unk74;
  char pad78[0xC];
  u16 unk84;
  u16 unk86;
  char pad88[2];
  u16 unk8A;
  char pad8C[0x18];
  s16 unkA4;
  char padA6[0x26];
  s16 unkCC;
  char padCE[0x1B];
  u8 unkE9;
  char padEA[5];
  u8 unkEF;
  char padF0[0xC];
  V3 vec;
  char pad108[0x18];
  char unk120[0x168];
  char unk288[0x80];
  s16 unk308;
  char pad30A[0x3E];
  SLOT_OF(Q) unk348;
} O;
typedef struct A
{
  s32 unk0;
  char pad4[0x10];
  s32 unk14;
  char pad18[8];
  u16 unk20;
  char pad22[0xA];
  SLOT_OF(O) unk2C;
  s32 unk30;
} A;
extern s32 D_80097EC0;
extern f64 D_801508A8;
extern f64 D_801508B0;
extern f64 D_801508B8;
extern u8 D_80146160[];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80131BD0 */
void func_80131BD0(void *, void *);
#endif
s32 func_800ED9C4(void);
s32 func_801112F0(void *, s32, u16);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C928 */
s32 func_8012C928(void *, f32, s32, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EF14 */
f32 func_8012EF14(void *, void *);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EA74 */
f32 func_8012EA74(void *, void *);
#endif
s32 func_800EDCF4(void *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 */
void func_800EB6D4(void *, s32);
#endif
void func_800EC880(void *, s32);
void func_800EC8EC(void *, void *);
s32 func_8012E040(s32);
s32 func_801202F4(void *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8013A738 */
s32 func_8013A738(void *, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80131DC8 */
s32 func_80131DC8(void *, s32);
#endif
s32 func_8013F820(void *);
s32 func_80142E80(void *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012BE50 */
s32 func_8012BE50(void *, s32);
#endif
s32 func_80110D7C(A *a, s32 arg1)
{
  O *o = SLOT_PTR(O, a->unk2C);
  char *p1 = o->unk288;
  V3 sv;
  s32 s5;
  s32 s2;
  s32 s1;
  s32 v1;
  s32 i;
  s32 r;
  u8 *p;
  f64 lim;
  s32 a1;
  Q *q;
  func_80131BD0(o, p1);
  sv = o->vec;
  if (func_800ED9C4() != 0)
  {
    func_800EB6D4(o, 3);
    o->unk18 = 3;
    return 1;
  }
  if (func_801112F0(o, arg1, a->unk20) != 0)
  {
    return 1;
  }
  s5 = func_8012C928(o, 1.0f, 0, 2) & 0xFFFF;
  if (s5 != 0)
  {
    if (arg1 == 1)
    {
      if (o->unk86 & 1)
      {
        if (o->unk86 & 0x20)
        {
          if (((f64) func_8012EF14(p1, ((u8 *) SLOT_PTR(Q, o->unk348)) + 0x18)) < D_801508A8)
          {
            if (((SLOT_PTR(Q, o->unk348)->unk28 & 0x200) && (o->unkE9 & 0x10)) && (func_800EDCF4(o, 0) != 0))
            {
              o->vec = sv;
              return 1;
            }
            q = SLOT_PTR(Q, o->unk348);
            if (q->unk26 & 0x30F8)
            {
              if (q->unk28 & 1)
              {
                i = 0;
                if (q->unk26 & 0x10)
                {
                  lim = D_801508B0;
                  p = D_80146160;
                  do
                  {
                    if (((f64) func_8012EA74(o->unk120, p)) < lim)
                    {
                      func_800EB6D4(o, 0x16);
                      return 1;
                    }
                    i++;
                    p += 12;
                  }
                  while (i < 4);
                }
                func_800EB6D4(o, 0x15);
                return 1;
              }
              if (q->unk28 & 2)
              {
                func_800EC880(o, 0x5C);
                func_800EC8EC(o, o);
                o->unk70 = 0;
                o->unk74 = 0x08000000;
                func_800EB6D4(o, (func_8012E040(0x1F4)) ? (0x2D) : (0x35));
                return 1;
              }
              if (q->unk28 & 0x400)
              {
                func_800EB6D4(o, 0xC1);
                o->unk84 |= 1;
                return 1;
              }
              func_800EB6D4(o, 3);
              o->unk18 = 3;
              return 1;
            }
            if (q->unk26 & 2)
            {
#ifdef TARGET_PC
              /* PC: the N64 reads the two 16-bit fields at +0x84 and +0x86 as one number. 0x180 lies in its low
               * half, the field at +0x86. */
              if ((o->unk86 & 0x180) == 0x180)
#else
              if (((*((u32 *) (&o->unk84))) & 0x180) == 0x180)
#endif
              {
                o->unk74 = 0x02000000;
                if ((o->unkA4 < 0x14) && (func_801202F4(o) != 0))
                {
                  if (D_80097EC0 & 0x10000)
                  {
                    func_800EC880(o, 0x5C);
                    func_800EC8EC(o, o);
                    o->unk70 = 0;
                    o->unk74 = 0x08000000;
                    a1 = (func_8012E040(0x1F4)) ? (0x2D) : (0x35);
                  }
                  else
                  {
                    a1 = 0x70;
                  }
                  func_800EB6D4(o, a1);
                  return 1;
                }
              }
              func_800EB6D4(o, 4);
              return 1;
            }
          }
        }
        else
          if (((f64) func_8012EF14(p1, ((u8 *) SLOT_PTR(Q, o->unk348)) + 0x18)) < D_801508B8)
        {
          v1 = SLOT_PTR(Q, o->unk348)->unk26;
          if (v1 & 2)
          {
            func_800EB6D4(o, 4);
            return 1;
          }
          if (v1 & 4)
          {
#ifdef TARGET_PC /* unk30 holds a 4-byte handle, and port_decls.h declares both parameters as records */
            s2 = func_8013A738((struct A_8013A738 *)o, SLOT_PTR(void, a->unk30));
#else
            s2 = func_8013A738(o, a->unk30);
#endif
            if ((s2 != 0) && (a->unk20 & 4))
            {
              s1 = *((s32 *) (((u8 *) o) + 0x60));
              o->unk8A &= 0xFFFB;
              if (func_80131DC8(o, s5) == arg1)
              {
                s1 = (s1 - 1) & 3;
                o->unk8A |= 4;
              }
              o->unkCC = s1;
              if (func_8013F820(o) != 0)
              {
                o->unk308 = s2;
                o->unk8A |= 0x1000;
                func_800EB6D4(o, 0xA);
                return 1;
              }
            }
          }
          if (func_80142E80(a) == 0)
          {
            func_800EB6D4(o, 3);
            o->unk18 = 3;
            return 1;
          }
          return 1;
        }
      }
    }
  }
  if (!(o->unk86 & 8))
  {
    return 0;
  }
  if (!(o->unk86 & 0x20))
  {
    v1 = func_8012BE50(o->unk120, 2);
    if ((v1 != (-1)) && (v1 == o->unkCC))
    {
      if (func_8013F820(o) != 0)
      {
        if (a->unk14 != 0)
        {
          if (o->unkEF & 1)
          {
            func_800EB6D4(o, 3);
            o->unk18 = 3;
            return 1;
          }
          func_800EB6D4(o, 0x1C);
          return 1;
        }
        if (a->unk20 & 4)
        {
#ifdef TARGET_PC /* unk30 holds a 4-byte handle, and port_decls.h declares both parameters as records */
          s2 = func_8013A738((struct A_8013A738 *)o, SLOT_PTR(void, a->unk30));
#else
          s2 = func_8013A738(o, a->unk30);
#endif
          if (s2 != 0)
          {
            o->unk308 = s2;
            func_800EB6D4(o, 0xA);
            return 1;
          }
        }
      }
    }
  }
  v1 = func_8012BE50(o->unk120, 0);
  if (v1 == (-1))
  {
    return 0;
  }
  if (o->unk86 & 0xA0)
  {
    u16 f;
    o->unkCC = v1;
    f = o->unk86;
    if (f & 0x400)
    {
      a1 = 0x19;
    }
    else
    {
      a1 = 0x1A;
      if (!(f & 0x800))
      {
        r = func_8013F820(o);
        a1 = 0x18;
        if (r == 0)
        {
          func_800EB6D4(o, 3);
          o->unk18 = 3;
          return 1;
        }
        o->unk8A &= 0xFFFE;
      }
    }
    func_800EB6D4(o, a1);
    return 1;
  }
  if (v1 == o->unkCC)
  {
    func_800EB6D4(o, 3);
    o->unk18 = 3;
    return 1;
  }
  return 0;
}
