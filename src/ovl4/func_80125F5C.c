#include "common.h"

typedef struct 
{
  char p0[0x24];
  s16 id;
  u16 f26;
} Inner;
typedef struct 
{
  char p0[0x82];
  u16 flags;
  char p1[0x88];
  int v10C;
  char p2[0x238];
  SLOT_OF(Inner) i348;
} Obj;
typedef struct 
{
  char p0[0x2C];
  SLOT_OF(Obj) a;
  SLOT_OF(Obj) b;
} Arg;
s32 func_8012D58C(Obj *, void *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EAC4 */
void func_8012EAC4(int, f32, void *);
#endif
s32 func_80125F5C(Arg *arg0)
{
  char sp10[16];
  if (SLOT_PTR(Obj, arg0->a)->flags & 4)
  {
#ifdef TARGET_PC
    /* PC: port_decls.h declares the last parameter f32 *. */
    func_8012EAC4(SLOT_PTR(Obj, arg0->a)->v10C, 80.0f, (f32 *)sp10);
#else
    func_8012EAC4(arg0->a->v10C, 80.0f, sp10);
#endif
    if (func_8012D58C(SLOT_PTR(Obj, arg0->a), sp10) & 0xFFFF)
    {
      if (SLOT_PTR(Obj, arg0->b)->flags & 1)
      {
        if (SLOT_PTR(Inner, SLOT_PTR(Obj, arg0->a)->i348)->f26 & 0x10)
          return 1;
      }
      if ((SLOT_PTR(Obj, arg0->b)->flags & 0x40) && (u16)(SLOT_PTR(Inner, SLOT_PTR(Obj, arg0->a)->i348)->id - 0x19) < 3)
        return 1;
      if ((SLOT_PTR(Obj, arg0->b)->flags & 0x80) && SLOT_PTR(Inner, SLOT_PTR(Obj, arg0->a)->i348)->id == 0xA6)
        return 1;
      if ((SLOT_PTR(Obj, arg0->b)->flags & 0x100) && (u16)(SLOT_PTR(Inner, SLOT_PTR(Obj, arg0->a)->i348)->id - 0x9C) < 4)
        return 1;
      if ((SLOT_PTR(Obj, arg0->b)->flags & 0x200) && (u16)(SLOT_PTR(Inner, SLOT_PTR(Obj, arg0->a)->i348)->id - 0xC4) < 4)
        return 1;
    }
  }
  return 0;
}
