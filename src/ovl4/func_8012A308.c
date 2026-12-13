#include "common.h"

typedef struct 
{
  u8 pad0[0xD0];
  s16 fD0;
  u8 padD2[0x2A];
  f32 fFC;
  f32 f100;
  u8 pad104[8];
  s32 f10C;
  u8 pad110[0x178];
  s32 f288;
  u8 pad28C[0xC];
  s32 f298;
  u8 pad29C[0x14];
  s32 f2B0;
} O;
typedef struct 
{
  u8 pad0[0x2C];
  O *a;
  O *b;
  u8 pad34[8];
  void *f3C;
} P;
typedef struct 
{
  f32 x;
  f32 y;
  f32 z;
  f32 w;
} V;
extern void func_8012C9F4(void *, void *, void *, f32, void *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E13C */
extern s32 func_8012E13C(s32, s32);
#endif
extern void func_8012E374(void *, void *, s32, void *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012ECA0 and func_80131BD0 */
extern void func_8012ECA0(void *, void *, void *);
extern void func_80131BD0();
#endif
s32 func_8012A308(P *p)
{
  V sp18;
  V sp28;
  if (p->a->fD0 >= 10)
  {
    p->a->f10C = p->a->f2B0;
    func_8012E374(((u8 *) p->b) + 0x2A0, ((u8 *) p->a) + 0x2A0, p->b->f10C, &sp18);
    sp18.y = p->a->f100;
    func_8012ECA0(&p->a->fFC, &sp18, &sp28);
    func_80131BD0(p->a, &sp28);
    return 1;
  }
  func_80131BD0(p->a, ((u8 *) p->a) + 0x288);
  p->a->f10C = func_8012E13C(p->a->f10C, p->a->f298);
  func_8012C9F4(p->a, p->a, p->f3C, 4.0f, ((u8 *) p->b) + 0x2A0, 0xFFFFE);
  p->a->fD0++;
  return 0;
}
