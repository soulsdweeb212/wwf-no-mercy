#include "common.h"

typedef struct 
{
  char p0[4];
  int state;
  char p8[4];
  u16 h0C;
  s16 h0E;
  char p10[0x10];
  int f20;
  int f24;
  char p28[0x1A];
  s16 h42;
  char p44[4];
  int f48;
  char p4c[0x14];
  f32 f60;
} G;
typedef struct 
{
  char p0[0x82];
  u16 h82;
} H;
extern G *D_8015A6F0;
extern H *D_8016B8E8;
extern H *D_80159618;
extern int D_800A9950;
extern int D_8016B594;
extern u8 D_80162A80;
extern u16 D_8014D218[];
extern f64 D_80150088;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800FCEB4 and func_8012E040 */
extern void func_800FCEB4();
extern int func_8012E040();
#endif
void func_80103120(void)
{
  int new_var;
  switch (D_8015A6F0->state)
  {
    case 0:
      if ((D_800A9950 & 0x400) || ((D_80162A80 & 1) && (D_8016B594 < 4)))
    {
      func_800FCEB4(0);
      return;
    }
      if (D_80159618->h82 & 1)
    {
      func_800FCEB4(0);
      return;
    }
      D_8015A6F0->h0E = 8;
      D_8015A6F0->h0C = D_8014D218[D_8015A6F0->h42];
      new_var = D_8015A6F0->f24;
        if (new_var == 1)
          return;
        if (new_var == 0x31)
        {
          D_8015A6F0->state++;
          return;
        }
        func_800FCEB4(0);
        return;

    case 1:
      if (D_8015A6F0->f24 != 0x31)
    {
      func_800FCEB4(0);
      return;
    }
      if (((f64) D_8015A6F0->f60) < D_80150088)
    {
      int v = D_8015A6F0->f48;
      if ((v == 0xB) | (v == 8))
      {
        if (func_8012E040(D_8015A6F0->f20) != 0)
        {
          D_8015A6F0->state = 2;
          return;
        }
        D_8015A6F0->state = 3;
        return;
      }
    }
      break;

    case 2:
      if (D_8015A6F0->f24 != 0x31)
    {
      func_800FCEB4(0);
      return;
    }
      if (!(D_8016B8E8->h82 & 2))
    {
      if (D_8015A6F0->f48 == 0xB)
      {
        D_8015A6F0->h0C = 0x20;
      }
      if (D_8015A6F0->f48 == 8)
      {
        D_8015A6F0->h0C = 0x10;
        return;
      }
    }
    else
    {
      D_8015A6F0->h0C = 0x10;
      return;
    }
      break;

    case 3:
      if (D_8015A6F0->f24 != 0x31)
    {
      func_800FCEB4(0);
      return;
    }
      break;

  }

}
