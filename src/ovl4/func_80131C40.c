#include "common.h"

typedef struct Obj_80131C40 
{
  u8 p0[0x82];
  u16 unk82;
  u8 p84[0x2E4 - 0x84];
  SLOT_OF(s8) unk2E4;
} Obj;
extern f32 func_8011CC80(void *, s32);
extern f32 D_8014DB90[];
extern f32 D_8014DB98[];
extern f32 D_8014DBA4[];
extern f32 D_8014DBB0[][2];
static inline f32 inline_fn(s32 arg0)
{
#ifdef TARGET_PC
  /* PC: the same element, without the comma in the index, which clang warns about. */
  return D_8014DBB0[arg0][0];
#else
  return D_8014DBB0[arg0][0, 0];
#endif
}

f32 func_80131C40(Obj *arg0, s32 arg1)
{
  f32 *new_var;
  s32 s1;
  f32 *tbl;
  f32 a;
  f32 b;
  f32 v;
  s32 t;
  s1 = *SLOT_PTR(s8, arg0->unk2E4);
  switch (s1)
  {
    case 1:
      tbl = D_8014DB90;
      break;

    case 2:
      tbl = D_8014DB98;
      break;

    case 3:
      tbl = D_8014DBA4;
      break;

  }

  new_var = tbl;
  for (;;)
  {
    v = func_8011CC80(arg0, 3);
    if ((*new_var) <= v)
    {
      break;
    }
    s1--;
#ifdef TARGET_PC
    new_var++; /* PC: C does not define the line below; a PC compiler leaves new_var as it is, the N64's steps it */
#else
    new_var = new_var++;
#endif
  }

  a = inline_fn(s1);
  b = D_8014DBB0[s1][1];
  t = arg1 & 8;
  if (t)
  {
    a = 2.0 * a;
    b = 2.0 * b;
  }
  if (arg1 & 0x10)
  {
    a = 1.5f;
  }
  if (arg1 & 0x20)
  {
    a = 1.5f;
  }
  if (arg0->unk82 & 2)
  {
    if (arg1 & 2)
    {
      a = 3.0f;
    }
    if (t)
    {
      a = 12.0f;
    }
  }
  if (arg1 & 0x40)
  {
    a = 8.0f;
  }
  if (!(arg1 & 1))
  {
    b = a;
  }
  return b;
}

