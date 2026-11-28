#include "common.h"

typedef struct 
{
  u8 txsize;
  u8 rxsize;
  u8 cmd;
  u8 typeh;
  u8 typel;
  u8 status;
} Pkt;
extern u8 D_8009ECD0[];
extern s32 D_8009ED0C;
extern u8 D_800A8758;
s32 func_80036CD0(s32, s32, s32);
s32 func_80037290(s32, u8 *);
void func_80037394(void);
void func_80037400(void);
s32 func_8002FC40(s32 arg0, s32 arg1, u8 *arg2)
{
  Pkt pkt;
  s32 res = 0;
  s32 i;
  u8 *p = D_8009ECD0;
  s32 tries = 2;
  func_80037394();
  do
  {
    if (res != 4)
    {
      D_8009ED0C = 1;
      for (i = 0; i < arg1; i++, *(p++) = 0)
      {
      }

      *(p++) = 1;
      *(p++) = 3;
      *p = 0;
      p[4] = 0xFE;
      D_800A8758 = 0xFE;
      res = func_80037290(1, D_8009ECD0);
      func_80036CD0(arg0, 0, 1);
    }
    res = func_80037290(0, D_8009ECD0);
    func_80036CD0(arg0, 0, 1);
    p = D_8009ECD0;
    p = p + arg1;
    pkt = *((Pkt *) p);
    res = (pkt.rxsize & 0xC0) >> 4;
    *arg2 = pkt.status;
    if (res == 0)
    {
      if ((pkt.typeh == 0) && (pkt.typel == 1))
      {
        if (pkt.status & 4)
        {
          res = 4;
        }
      }
      else
      {
        res = 0xB;
      }
    }
    else
      if (res & 8)
    {
      res = 1;
    }
    else
    {
      res = 4;
    }
  }
  while ((res == 4) && ((tries--) >= 0));
  func_80037400();
  return res;
}
