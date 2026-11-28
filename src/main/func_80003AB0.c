#include "common.h"

extern void func_8000062C(void *, void *, int);
extern u32 *func_800007D4(int);
extern void func_8000093C(void *);
extern char D_16C31D8[];
extern char D_1BD150[];
extern u32 *D_80062C10;
extern u32 *D_80062C14;
void func_80003AB0(void)
{
  u32 *tmp;
  u32 *p;
  u32 i;
  u32 a;
  u32 b;
  u32 f;
  D_80062C10 = func_800007D4(0x1300C);
  func_8000062C(D_16C31D8, D_80062C10, 0x1300C);
  D_80062C14 = func_800007D4(0x13008);
  tmp = func_800007D4(4);
  p = D_80062C10;
  for (i = 0; i < 0x4C02; i++)
  {
    a = *(p++);
    b = *p;
    f = a;
    a = a & (~1);
    b = b & (~1);
    a = a + ((u32) D_1BD150);
    b = b + ((u32) D_1BD150);
    if (f & 1)
    {
      func_8000062C((void *) a, tmp, 4);
      D_80062C14[i] = *tmp;
    }
    else
    {
      D_80062C14[i] = b - a;
    }
  }
  func_8000093C(tmp);
}
