#include "common.h"

typedef struct 
{
  u8 p0[0x18];
  s32 unk18;
  u8 p1C[0x24 - 0x1C];
  s32 unk24;
  u8 p28[0x8A - 0x28];
  u16 unk8A;
  u8 p8C[0xA2 - 0x8C];
  s16 unkA2;
  u8 pA4[0x10C - 0xA4];
  s32 unk10C;
  u8 p110[0x298 - 0x110];
  s32 unk298;
  u8 p29C[0x2EC - 0x29C];
  u8 unk2EC;
} Obj;
typedef struct 
{
  u8 p0[0x14];
  s32 unk14;
  u8 p18[8];
  u16 unk20;
  u8 p22[0xA];
  SLOT_OF(Obj) unk2C;
  SLOT_OF(Obj) unk30;
} Arg;
extern s32 func_8013FEF4(Obj *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 and func_8012FFF0 */
extern void func_8012F848(Obj *, s32, s32);
extern void func_8012FFF0(void);
#endif
extern s32 func_800ED9C4(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 and func_8013E870 */
extern s32 func_8013E870(Obj *, Obj *, u16);
extern void func_800EB6D4(Obj *, s32);
#endif
extern s32 func_8013F2B4(Arg *);
extern s32 func_8012E294(s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E13C */
extern s32 func_8012E13C(s32, s32);
#endif
extern void func_8012F660(Arg *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C00C and func_8012C928 */
extern void func_8012C00C(Obj *, f32);
extern void func_8012C928(Obj *, f32, s32, s32);
#endif
void func_8013F9DC(Arg *arg0)
{
  Obj *o;
  switch (SLOT_PTR(Obj, arg0->unk2C)->unk18)
  {
    case 0:
      func_8012F848(SLOT_PTR(void, arg0->unk2C), func_8013FEF4(SLOT_PTR(Obj, arg0->unk2C)), 6);
      SLOT_PTR(Obj, arg0->unk2C)->unk18++;
      break;

    case 1:
      o = SLOT_PTR(Obj, arg0->unk2C);
      if (o->unkA2 == 1)
    {
#ifdef TARGET_PC
      /* PC: the N64 call passes no argument: o is still in a0, where the callee reads it. The PC passes it. */
      func_8012FFF0(o);
#else
      func_8012FFF0();
#endif
      func_8012F848(SLOT_PTR(void, arg0->unk2C), 0x2F8B, 1);
      SLOT_PTR(Obj, arg0->unk2C)->unk18 = 3;
      o = SLOT_PTR(Obj, arg0->unk2C);
    }
      func_8012C00C(o, 4.0f);
      func_8012C928(SLOT_PTR(void, arg0->unk2C), 2.0f, 0, 0xFFFFE);
      return;

    case 2:
      SLOT_PTR(Obj, arg0->unk2C)->unk18++;
    case 3:
      if (func_800ED9C4() == 0)
    {
      if (func_8013E870(SLOT_PTR(void, arg0->unk2C), SLOT_PTR(void, arg0->unk30), arg0->unk20))
      {
        SLOT_PTR(Obj, arg0->unk2C)->unk8A |= 8;
        return;
      }
      else
        if (arg0->unk14 != 0)
      {
        func_800EB6D4(SLOT_PTR(void, arg0->unk2C), 0x1B);
        SLOT_PTR(Obj, arg0->unk2C)->unk18 = 2;
        return;
      }
      else
        if (func_8013F2B4(arg0) != 0)
      {
        return;
      }
    }
      func_8012F848(SLOT_PTR(void, arg0->unk2C), 0x2F7D, 1);
#ifdef TARGET_PC
      /* PC: the N64's statement; with the handle macros it needs more than one line. */
      SLOT_PTR(Obj, arg0->unk2C)->unk298 = func_8012E294(SLOT_PTR(Obj, arg0->unk2C)->unk24,
                                                         SLOT_PTR(Obj, arg0->unk2C)->unk10C)
                                           / SLOT_PTR(Obj, arg0->unk2C)->unk2EC;
#else
      arg0->unk2C->unk298 = func_8012E294(arg0->unk2C->unk24, arg0->unk2C->unk10C) / arg0->unk2C->unk2EC;
#endif
      SLOT_PTR(Obj, arg0->unk2C)->unk18++;
      break;

    case 4:
      SLOT_PTR(Obj, arg0->unk2C)->unk10C = func_8012E13C(SLOT_PTR(Obj, arg0->unk2C)->unk10C, SLOT_PTR(Obj, arg0->unk2C)->unk298);
      func_8012F660(arg0, 0);
      break;
  }

  func_8012C00C(SLOT_PTR(void, arg0->unk2C), 4.0f);
  func_8012C928(SLOT_PTR(void, arg0->unk2C), 2.0f, 0, 0xFFFFE);
}
