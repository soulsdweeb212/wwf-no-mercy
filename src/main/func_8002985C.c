#include "common.h"

typedef struct 
{
  u8 p0[4];
  s32 f4;
  u8 p1[0x3C];
  s32 f44;
  s32 f48;
  u8 p2[0x2C];
  s32 f78;
  s32 f7C;
  s32 f80;
  u8 p3[0x1A];
  s16 f9E;
  u8 p4[6];
  s16 fA6;
  u8 p5[8];
  s16 fB0;
  u8 p6[0x8A];
} Ent;
typedef struct 
{
  u8 p0[0x10];
  s32 f10;
  s32 pad;
  struct 
  {
    s32 a;
    s32 b;
  } e[1];
} Src;
void func_80029470(Ent *);
extern s32 D_8008D284;
extern Ent *D_8008D290;
extern s32 D_8008D2A0;
s32 func_8002985C(Src *a, s32 b, s32 c, s32 d, s32 n)
{
  Ent *best;
  Ent *p;
  Ent *q;
  s32 i;
  s32 min;
  s32 v;
  if (n == (-1))
  {
    n = a->e[b].b;
  }
  min = n + 1;
  for (i = 4, q = D_8008D290, p = q; i < D_8008D284; i++, p++, q++)
  {
      if (p->f4 == 0)
      {
        func_80029470(q);
        p->fA6 = b;
        p->f78 = (s32) a;
        p->f9E = c;
        p->fB0 = d;
        p->f48 = n;
        p->f44 = D_8008D2A0;
        v = a->f10;
        D_8008D2A0++;
        if (v != 0)
        {
          p->f7C = v;
        }
        v = a->e[b].a;
        p->f80 = v;
        p->f4 = v;
        return p->f44;
      }
      if (p->f78 != 0)
      {
        v = p->f48;
        if (v < min)
        {
          min = v;
          best = p;
        }
      }
  }
  if (min < n)
  {
    func_80029470(best);
    best->fA6 = b;
    best->f78 = (s32) a;
    best->f9E = c;
    best->fB0 = d;
    best->f48 = n;
    best->f44 = D_8008D2A0;
    v = a->f10;
    D_8008D2A0++;
    if (v != 0)
    {
      best->f7C = v;
    }
    v = (best->f80 = a->e[b].a);
    best->f4 = v;
    return best->f44;
  }
  return 0;
}
