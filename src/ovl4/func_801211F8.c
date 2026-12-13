#include "common.h"

typedef struct 
{
  s32 f0;
  u8 p0[0x74 - 4];
  s32 f74;
  u8 p1[0x80 - 0x78];
  u16 f80;
  u16 f82;
  u8 p2[0x9E - 0x84];
  s16 f9E;
  s16 fa0;
  u8 p3[0x114 - 0xA2];
  f32 f114[6];
  u8 p4[0x358 - 0x12C];
} Ent;
extern Ent D_80159990[4];
extern f64 D_80150DA8;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB704 and func_8012EA74 */
extern f32 func_8012EA74(void *, void *);
extern void func_800EB704(void *, s32);
#endif
void func_801211F8(Ent *arg0, s32 arg1)
{
  s32 i;
  for (i = 0; i < 4; i++)
  {
    if (i != arg0->f9E && D_80159990[i].fa0 != -1)
    {
      u16 f = D_80159990[i].f82;
      if (f & 2)
      {
        if (!(f & 1) && !(D_80159990[i].f80 & 1) && !(f & 0x800))
        {
          if (func_8012EA74(arg0->f114 + 3, D_80159990[i].f114 + 3) <= D_80150DA8)
          {
            func_800EB704(&D_80159990[i], 0x70);
            D_80159990[i].f74 = arg1 | 0x80000;
            D_80159990[i].f0 = arg0->f9E;
          }
        }
      }
    }
  }
}
