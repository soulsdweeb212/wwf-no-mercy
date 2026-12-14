#include "common.h"

typedef struct B
{
  u8 pad0[0x18];
  s32 state;
  u8 pad1c[0x58];
  u32 f74;
  u8 pad78[8];
  s16 f80;
  u16 f82;
  u16 f84;
  u8 pad86[0x1C];
  s16 fA2;
  s16 fA4;
  s16 fA6;
  u8 padA8[0x2A0];
  s32 f348;
  u8 pad34c[4];
  SLOT_OF(void) f350;
  s32 f354;
} B;
typedef struct A
{
  u8 pad0[0x2C];
  SLOT_OF(B) a;
  SLOT_OF(void) b;
} A;
extern u8 D_80147B7C[];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C00C, func_8012C928 and func_8012F848 */
extern void func_8012C00C(B *, f32);
extern void func_8012C928(B *, f32, s32, s32);
extern void func_8012F848(B *, s32, s32);
#endif
extern void func_8012F660(A *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80112074 */
extern void func_80112074(void *, B *);
#endif
static inline u16 inline_fn(B *arg0)
{
  return arg0->f84;
}

void func_800EB334(A *self)
{
  B *s0 = SLOT_PTR(B, self->a);
  s32 v1;
  if (s0->state >= 5)
  {
    func_8012C00C(s0, 4.0f);
    if (SLOT_PTR(void, s0->f350) == 0)
    {
      if (s0->fA4 > 10)
      {
        func_8012C928(s0, 2.0f, 0, 2);
      }
    }
    else
    {
      func_8012C928(s0, 1.0f, 0, 2);
    }
  }
  else
  {
    func_8012C00C(s0, 4.0f);
    func_8012C928(s0, 4.0f, 0, 2);
  }
  switch (s0->state)
  {
    case 0:
      s0->f354 = s0->f348;
      func_8012F848(s0, ((-(inline_fn(s0) & 1)) & 0x32F5) | 0x32F4, 3);
      s0->state++;
      break;

    case 1:
      if (s0->fA2 <= 0)
    {
      func_8012F848(s0, s0->fA6 + 2, 3);
      s0->state++;
    }
      break;

    case 2:
      v1 = s0->fA2 <= 0;
      if (v1)
    {
      func_8012F848(s0, s0->fA6 + 2, 3);
      s0->state++;
    }
      break;

    case 3:
      func_8012F660(self, 0);
      break;

    case 4:
      func_80112074(SLOT_PTR(void, self->b), s0);
      v1 = 0x32FC;
      if (s0->f74 & 0x2000)
    {
      v1 = 0x32FA;
    }
      func_8012F848(s0, v1 + (inline_fn(s0) & 1), 3);
      if (s0->f82 & 0x40)
    {
      s0->f350 = PTR_SLOT(D_80147B7C);
    }
      s0->f80 = 4;
      s0->state++;
      break;

    case 5:
      func_8012F660(self, 0x200);
      break;

  }

}
