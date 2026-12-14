#include "common.h"

typedef struct 
{
  u8 pad0[0x18];
  s32 f18;
  u8 pad1[0x60 - 0x1C];
  s32 f60;
  u8 pad2[0x82 - 0x64];
  u16 f82;
  u8 pad3[0xF7 - 0x84];
  u8 fF7;
} ObjA;
typedef struct 
{
  u8 pad0[0xCC];
  s16 fCC;
  u8 pad1[0xEE - 0xCE];
  u8 fEE;
  u8 pad2[8];
  u8 fF7;
} ObjB;
typedef struct 
{
  u8 pad[0x2C];
  SLOT_OF(ObjA) a;
  SLOT_OF(ObjB) b;
} Ctl;
extern s16 D_801451F0[];
extern s16 D_801451F8[];
extern s16 D_80145200[];
extern s16 D_80145204[];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 */
void func_800EB6D4(ObjA *, s32);
#endif
s32 func_800F01B4(ObjA *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80112074, func_8012E040 and func_8012F848 */
void func_80112074(ObjB *, ObjA *);
s32 func_8012E040(s16);
void func_8012F848(ObjA *, s32, s32);
#endif
void func_800EFFB8(Ctl *arg0, s32 arg1)
{
  s32 idx;
  short idx2;
  if (SLOT_PTR(ObjA, arg0->a)->f82 & 0x400)
  {
    if ((SLOT_PTR(ObjB, arg0->b)->fF7 & 1) && (SLOT_PTR(ObjA, arg0->a)->f60 == SLOT_PTR(ObjB, arg0->b)->fCC))
    {
      SLOT_PTR(ObjB, arg0->b)->fF7 &= 0xFE;
      if (SLOT_PTR(ObjA, arg0->a)->fF7 & 4)
      {
        if (func_8012E040(*((s16 *) (((u8 *) D_80145200) + ((SLOT_PTR(ObjB, arg0->b)->fEE >> 1) & 2)))))
        {
          func_800EB6D4(SLOT_PTR(ObjA, arg0->a), 0xC7);
          return;
        }
      }
      else
      {
        idx = (arg1 != 0) * 2;
        idx2 = idx;
        if (SLOT_PTR(ObjB, arg0->b)->fEE & 4)
        {
          idx2 = idx | 1;
        }
        if (func_8012E040(D_801451F0[idx2]))
        {
          func_8012F848(SLOT_PTR(ObjA, arg0->a), func_800F01B4(SLOT_PTR(ObjA, arg0->a)), 0xE);
          func_800EB6D4(SLOT_PTR(ObjA, arg0->a), 0xC6);
          return;
        }
      }
    }
    if (SLOT_PTR(ObjB, arg0->b)->fF7 & 2)
    {
      SLOT_PTR(ObjB, arg0->b)->fF7 &= 0xFD;
      func_80112074(SLOT_PTR(ObjB, arg0->b), SLOT_PTR(ObjA, arg0->a));
      if (SLOT_PTR(ObjA, arg0->a)->fF7 & 4)
      {
        if (func_8012E040(*((s16 *) (((u8 *) D_80145204) + ((SLOT_PTR(ObjB, arg0->b)->fEE >> 1) & 2)))))
        {
          func_800EB6D4(SLOT_PTR(ObjA, arg0->a), 0xC7);
          return;
        }
        func_800EB6D4(SLOT_PTR(ObjA, arg0->a), 0xCA);
        SLOT_PTR(ObjA, arg0->a)->f18 = 2;
        return;
      }
      else
      {
        idx = (arg1 != 0) * 2;
        idx2 = idx;
        if (SLOT_PTR(ObjB, arg0->b)->fEE & 4)
        {
          idx2 = idx | 1;
        }
        if (func_8012E040(D_801451F8[idx2]))
        {
          func_8012F848(SLOT_PTR(ObjA, arg0->a), func_800F01B4(SLOT_PTR(ObjA, arg0->a)), 0xE);
          func_800EB6D4(SLOT_PTR(ObjA, arg0->a), 0xC6);
          return;
        }
      }
      func_800EB6D4(SLOT_PTR(ObjA, arg0->a), 0xCA);
    }
  }
}
