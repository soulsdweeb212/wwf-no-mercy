#include "common.h"

typedef struct 
{
  u8 pad[0x28];
  void *fn;
} Obj;
typedef struct 
{
  u8 pad[0x20];
  s32 f20;
} Arg1;
extern void *D_800A9968;
extern void *D_800A996C;
extern void *D_800A9970;
extern void *D_800A9974;
extern void *D_800A9978;
extern void *D_800A997C;
extern void func_800331B8();
Obj *func_80033B90(s32, s32, s32, s32, s32);
s32 func_8002AD88();
s32 func_8002ADCC();
void func_8002AA90(s32);
void func_8002A948(Obj **arg0, Arg1 *arg1, s32 arg2)
{
  Obj *o = func_80033B90(0, 0, arg2, 1, 0x2C);
  s32 *new_var;
  *arg0 = o;
  o->fn = func_800331B8;
  D_800A9968 = func_80033B90(0, 0, arg2, func_8002AD88(), 0x28);
  D_800A996C = func_80033B90(0, 0, arg2, func_8002ADCC(), 2);
  D_800A9970 = func_80033B90(0, 0, arg2, 1, 0x34);
  new_var = &arg1->f20;
  D_800A9974 = func_80033B90(0, 0, arg2, 1, 0x20);
  D_800A9978 = func_80033B90(0, 0, arg2, 1, 0x30);
  D_800A997C = func_80033B90(0, 0, arg2, 1, 8);
  func_8002AA90(*new_var);
}
