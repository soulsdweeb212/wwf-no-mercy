#include "common.h"

typedef struct Obj Obj;
struct Obj
{
  s32 f0;
  s32 (*f4)(Obj *, s16 *, s32, s32, void *);
  s32 (*f8)(Obj *, s32, s32);
  s32 pad[1];
  s32 f10;
};
typedef struct 
{
  s32 f0;
  u8 pad4[0x18];
  s32 f1C;
  s32 f20;
  u8 pad24[0x14];
  Obj *f38;
  u8 pad3c[0xC];
  s32 f48;
} Big;
extern Big *D_80053740;
extern int func_800340E0(Big *);
extern s32 func_80034174(Big *, s32);
extern s32 func_80034208();
typedef struct Cb
{
  s32 pad[2];
  s32 (*f8)(struct Cb *);
  s32 pad2;
  s32 f10;
} Cb;
void *func_80033EEC(void *arg0, s32 *arg1, s32 arg2, s32 arg3)
{
  Cb *sp18;
  s16 sp1C;
  Big *b = D_80053740;
  s32 n = arg3;
  u8 *p = arg0;
  s32 *src = (s32 *) arg2;
  s32 cnt;
  Obj *o;
  sp1C = 0;
  if (b->f0 == 0)
  {
    *arg1 = 0;
  }
  else
  {
    b->f1C = func_80034208(b, &sp18);
    if ((b->f1C - b->f20) < n)
    {
      do
      {
        b->f1C &= ~0xF;
        sp18->f10 += func_80034174(b, sp18->f8(sp18));
        b->f1C = func_80034208(b, &sp18, sp18);
      }
      while ((b->f1C - b->f20) < n);
    }
    b->f1C &= ~0xF;
    if (n > 0)
    {
      do
      {
        cnt = b->f48;
        if (n < cnt)
        {
          cnt = n;
        }
        ((s32 *) p)[0] = 0x07000000;
        ((s32 *) p)[1] = 0;
        o = b->f38;
        o->f8(o, 6, (s32) src);
        n -= cnt;
        p = (u8 *) o->f4(o, &sp1C, cnt, b->f20, p + 8);
        src += cnt;
        b->f20 += cnt;
      }
      while (n > 0);
    }
    *arg1 = (p - ((u8 *) arg0)) >> 3;
    func_800340E0(b);
  }
  return p;
}
