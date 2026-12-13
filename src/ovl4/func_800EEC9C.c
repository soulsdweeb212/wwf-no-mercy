#include "common.h"

typedef struct 
{
  u8 pad[0x26];
  u16 s26;
} T;
typedef struct 
{
  u8 pad0[0x82];
  u16 f82;
  u8 pad1[0x234];
  f32 f2B8;
  u8 pad2[0x8C];
  T *p348;
} A;
typedef struct 
{
  u8 pad0[0x82];
  u16 f82;
  u8 pad1[0x7C];
  f32 f100;
} B;
typedef struct 
{
  u8 pad0[0x20];
  u16 f20;
  u16 f22;
  u8 pad1[8];
  A *a;
  B *b;
} S;
extern u32 D_80097EC0;
extern f64 D_8014E9B0;
extern f64 D_8014E9B8;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 */
extern void func_800EB6D4(void *, s32);
#endif
s32 func_800EEC9C(S *arg0)
{
  A *a;
  int new_var;
  S *s = arg0;
  new_var = 0xF00;
  if (D_80097EC0 & 0x10000)
  {
    a = s->a;
    if (a->f82 & 1)
    {
      if (!(s->f22 & 1))
      {
        if (!(s->f22 & 0xC000))
        {
          return 0;
        }
        if (!(s->b->f82 & 0x400))
        {
          return 0;
        }
        if (!((D_8014E9B0 < a->f2B8) || (D_8014E9B8 < s->b->f100)))
        {
          return 0;
        }
        if (!(a->p348->s26 & (s->f20 & new_var)))
        {
          return 0;
        }
      }
      func_800EB6D4(a, 0xC8);
      return 1;
    }
  }
  return 0;
}
