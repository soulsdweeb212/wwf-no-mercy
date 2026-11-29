#include "common.h"

extern void func_800FCEB4(int);
extern int func_8012E040(int);
extern f64 D_8014FC48;
extern struct { char p0[4]; int st; char p1[0xC - 8]; u16 x0C; char p2[0x20 - 0xE]; int x20; int x24; char p3[0x48 - 0x28]; int x48; char p4[0x60 - 0x4C]; f32 f60; } *D_8015A6F0;
void func_800FD98C(void)
{
  switch (D_8015A6F0->st)
  {
    case 0:
      D_8015A6F0->x0C = 0x8000;
      D_8015A6F0->st++;
      break;
    case 1:
      switch (D_8015A6F0->x24) {
      case 0xB: break;
      case 1:
      if ((((f64) D_8015A6F0->f60) < D_8014FC48) && func_8012E040(D_8015A6F0->x20)) {
        switch (D_8015A6F0->x48) {
          case 8: func_800FCEB4(0x2E); break;
          case 11:
            if (func_8012E040(0x2EE)) func_800FCEB4(0x15);
            else func_800FCEB4(0x2B);
            break;
          default: func_800FCEB4(0); break;
        }
      } else {
        func_800FCEB4(0);
      }
      break;
      default: func_800FCEB4(0); break;
      }
      break;
  }
}
