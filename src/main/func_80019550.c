#include "common.h"

typedef struct
{
  u16 *p;
  u8 pad[0x30];
} Ent34;
extern Ent34 D_800A4074[][28];
extern u16 D_8005002C[];
extern u8 D_80050030[];
extern s32 D_80050034;
extern u16 D_80076D20[];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80003C94 */
s32 func_80003C94(void *, s32, void *);
#endif
void func_80019550(s16 arg0, s8 *arg1, s16 arg2, s32 arg3)
{
  u8 sp10[0x10];
  u16 *base;
  u32 i;
  s32 j;
  u16 v;
  u16 m;
  u32 w;
  u16 *e;
  s32 c15;
  base = D_800A4074[arg0][arg2].p;
  if (D_80050034 != 0)
  {
    func_80003C94(sp10, 0x10F5, D_80076D20);
    D_80050034 = 0;
  }
  i = 0;
  do
  {
    if (arg1[i + 2] > (0 ^ 0))
    {
      for (j = arg3; ((u8) j) < (((u8) arg3) + 16); j++)
      {
        e = (u16 *)((u8)j * 2 + (u32)base);
        c15 = D_8005002C[i];
        v = e[16];
        m = c15;
        w = v;
        if ((w & (~m)) == 0)
        {
          if (w >= 2)
          {
            if (arg1[i + 2] < 0x20)
            {
              c15 = 1;
              w = (u32) (((s32) (v & m)) >> D_80050030[i]);
              c15 = 15 - (w >> c15);
              *e = D_80076D20[(arg1[i + 2] * 16) + c15];
            }
            else
            {
              *e = 1;
            }
          }
        }
      }

    }
    i++;
  }
  while (i < 2);
}
