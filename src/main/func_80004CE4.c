#include "common.h"

typedef struct 
{
  u64 ab;
  u8 name1[8];
  s32 c;
  s16 d;
  s16 e;
  u8 name2[8];
  s16 f;
} Hdr;
extern Hdr D_80062CB0;
extern s32 D_80062CC0;
extern u8 D_80043630[];
extern u8 D_80043638[];
extern char D_80062CA8[];
extern char D_80062EA8[];
extern s16 D_80062CAA;
extern s32 func_80004054(s16);
extern s32 func_800300E0(void);
extern void bcopy(void *, void *, s32);
s32 func_80004CE4(void)
{
  s32 r;
  u32 i;
  Hdr *p;
  s32 k;
  r = func_800300E0();
  if (r == 0)
  {
    k = 0x80721;
    i = 0;
    p = &D_80062CB0;
    p->ab = 1;
    D_80062CC0 = k;
    do
    {
      p->name1[i] = D_80043630[i];
      p->name2[i] = D_80043638[i];
      i++;
    }
    while (i < 8);
    i = 0;
    p->f = 0;
    D_80062CAA = 0x4000;
    do
    {
      p->d = i;
      p->e = i;
      bcopy(D_80062CA8, D_80062EA8, 0x80);
      r = func_80004054(i);
      if (0 == r)
      {
        r = 1;
        break;
      }
      i++;
    }
    while (i < 0x3FE);
  }
  return r;
}
