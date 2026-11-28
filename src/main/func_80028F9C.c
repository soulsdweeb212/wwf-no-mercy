#include "common.h"

extern f64 D_80055E90;
typedef struct 
{
  char pad0[0xC];
  s32 limit;
  char pad10[8];
  s32 pos;
  char pad1C[8];
  f32 out;
  char pad28[0xC];
  u8 *ptr;
  char pad38[0x34];
  f32 mul;
  f32 val;
  char pad74[0x30];
  u16 cnt;
} S28F9C;
void func_80028F9C(S28F9C *x)
{
  S28F9C *a = x;
  f32 v;
  u8 b;
  u8 c;
  u16 n;
  int new_var;
  u16 m;
  do
  {
    a->pos = a->pos + 0x100;
    n = a->cnt - 1;
    a->cnt = n;
    new_var = 2;
    if (n == 0)
    {
      b = *(a->ptr++);
      c = b;
      if (c >= 0x80)
      {
        v = ((f32) (c & 0x7F)) - D_80055E90;
        a->val = v;
        a->out = v * a->mul;
        c = *(a->ptr++);
        if (c >= 0x80)
        {
          m = (c & 0x7F) << 8;
          a->cnt = m;
          a->cnt = (m + new_var) + (*(a->ptr++));
        }
        else
        {
          a->cnt = c + new_var;
        }
      }
      else
      {
        v = ((f32) c) - D_80055E90;
        a->cnt = 1;
        a->val = v;
        a->out = v * a->mul;
      }
    }
  }
  while ((a->pos - a->limit) < 0);
}
