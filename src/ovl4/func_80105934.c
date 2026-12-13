#include "common.h"

typedef struct 
{
  int id;
  int state;
  char p8[4];
  u16 c;
  u16 e;
  u16 h10;
  char p12[0x12];
  int f24;
  char p28[0x20];
  int f48;
  char p4c[0x20];
  float f6C[8];
} S;
typedef struct 
{
  char p0[0x14];
  int f14;
  char p18[0xB4];
  short hCC;
} P;
extern S *D_8015A6F0;
extern P *D_80159618;
extern P *D_8016B8E8;
extern u16 D_8014D228[];
extern double D_801501B0;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800FCEB4 */
extern void func_800FCEB4();
#endif
void func_80105934(void)
{
  S *a = D_8015A6F0;
  u16 v;
  switch (a->state)
  {
    case 0:
      if (a->id == 0x39)
    {
      v = D_8014D228[D_80159618->hCC];
      a->h10 = v;
    }
    else
    {
      v = D_8014D228[D_80159618->hCC];
      a->h10 = 0;
      v |= 4;
    }
      a->c = v;
 do { D_8015A6F0->state++; } while (0);
      break;

    case 1:
      switch (a->f24)
    {
      case 1:
        if (a->id == 0x3A)
      {
        func_800FCEB4(0);
        break;
      }
        a->c = a->h10;

      case 2:
        ;
        ;
        if (D_8015A6F0->f48 == 0x19)
      {
        if (D_8015A6F0->f6C[D_80159618->hCC] < D_801501B0)
        {
          if (D_8016B8E8->f14 == 1)
          {
            func_800FCEB4(1);
          }
          else
          {
            D_8015A6F0->e = 0xF00;
            func_800FCEB4(0x77);
          }
        }
      }
      else
        if (D_8016B8E8->f14 != 1)
      {
        D_8015A6F0->e = 0xF00;
        func_800FCEB4(0x77);
      }
      else
      {
        func_800FCEB4(0);
      }
        break;

      case 4:
        func_800FCEB4(0x77);
        break;

      default:
        func_800FCEB4(0);
        break;

    }

      break;

  }

}
