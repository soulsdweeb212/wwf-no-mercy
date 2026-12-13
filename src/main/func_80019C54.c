#include "common.h"

#ifdef TARGET_PC
/* PC: port_decls.h declares D_800A4050; its records are port.h's ModelPart. */
#else
typedef struct 
{
  u8 b[0x34];
} Ent34;
extern Ent34 D_800A4050[][28];
#endif
extern s8 D_8004FCFC[];
void func_8000CAF8(void *, s16, s16, s32, s32, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80019550 */
void func_80019550(s16, s16 *, s8, s32);
#endif
void func_80019C54(s16 arg0, s16 *arg1, s8 *arg2, s32 arg3)
{
  s32 add;
  s32 big;
  u32 t;
  if ((*arg2) != 0)
  {
    t = arg3 & 0xFF;
    big = ((-(t >= 6)) & 3) | 2;
    do
    {
      add = big;
      if (t < 4)
      {
        if (add)
        {
          add = 1;
        }
        else
        {
          add = 1;
        }
      }
      if (((*arg1) != 0) && (D_8004FCFC[*arg2] == 8))
      {
        func_8000CAF8(&D_800A4050[arg0][*arg2], *arg1, (*arg1) + add, 0x20, 0x20, 0, 0);
        func_80019550(arg0, arg1, *arg2, 0x20);
      }
      arg2++;
      arg1 += 2;
    }
    while ((*arg2) != 0);
  }
}
